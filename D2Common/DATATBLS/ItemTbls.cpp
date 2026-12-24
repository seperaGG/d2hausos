#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Common\\DATATBLS\\ItemTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>
#include <stdlib.h>
#include "../hell/Archive.h"
#include "../DRLG/Drlg.h"

struct ITEMMODCODE
{
 	const char	*pszCode;
 	int			nModOffset;
};
typedef struct ITEMMODCODE ITEMMODCODE;
struct WEAPONGROUP
{
 	char		szName[16];
 	int			nWeaponGroup;
};
typedef struct WEAPONGROUP WEAPONGROUP;

struct BOOKSPELL
{
 	DWORD		dwScrollSpellCode;
 	DWORD		dwBookSpellCode;
 	int			nSpellOffset;
 	int			nSkillScrollOffset;
 	int			nSkillBookOffset;
};
typedef struct BOOKSPELL BOOKSPELL;

struct GEMCONVERSION
{
 	DWORD		dwCode;
 	int			nGemOffset;
};
typedef struct GEMCONVERSION GEMCONVERSION;

#define NUM_WEAPON_GROUPS		14
#define NUM_SPELLFUNCOFFSETS	23
#define NUM_GEMOFFSETS			35

static ITEMMODCODE sgtItemModCodes[] =
{
	{ "ar00", 0 }, { "ar01", 3 }, { "ar02", 5 }, { "ar03", 6 }, { "ar04", 92 }, { "ar05", 97 },
	{ "ar06", 93 }, { "ar07", 4 }, { "ar08", 1 }, { "ar09", 2 }, { "st00", 7 }, { "dx00", 8 }, { "vt00", 9 },
	{ "in00", 10 }, { "mm00", 11 }, { "mm01", 12 }, { "mm03", 65 }, { "mh00", 13 }, { "mh01", 14 },
	{ "mh03", 66 }, { "ht00", 15 }, { "ht01", 96 }, { "bl00", 16 }, { "bl01", 82 }, { "bl02", 83 },
	{ "bl03", 84 }, { "dc00", 17 }, { "dc01", 18 }, { "dc02", 95 }, { "dc03", 19 }, { "df00", 20 },
	{ "df01", 21 }, { "dl00", 22 }, { "dl01", 23 }, { "dp00", 24 }, { "dp01", 25 }, { "dp02", 26 },
	{ "dm00", 28 }, { "dm01", 27 }, { "dm02", 29 }, { "dm03", 30 }, { "md00", 98 }, { "md01", 99 },
	{ "md02", 100 }, { "md03", 101 }, { "rf00", 31 }, { "rf01", 32 }, { "rl00", 33 }, { "rl01", 34 },
	{ "rc00", 35 }, { "rc01", 36 }, { "rm00", 37 }, { "rm01", 38 }, { "rp00", 39 }, { "rp01", 40 },
	{ "ra00", 41 }, { "ra01", 42 }, { "af00", 43 }, { "af01", 44 }, { "al00", 45 }, { "al01", 46 },
	{ "am00", 47 }, { "am01", 48 }, { "ac00", 49 }, { "ac01", 50 }, { "du00", 51 }, { "du01", 52 },
	{ "lf00", 53 }, { "at00", 54 }, { "at01", 55 }, { "at02", 56 }, { "at03", 57 }, { "at04", 105 },
	{ "ib00", 58 }, { "ib01", 59 }, { "ko00", 60 }, { "hl08", 61 }, { "hl10", 94 }, { "hl11", 62 },
	{ "hl12", 63 }, { "hl13", 116 }, { "tm00", 64 }, { "sk00", 67 }, { "sk01", 68 }, { "sk02", 69 },
	{ "sk03", 70 }, { "sk04", 71 }, { "sk05", 72 }, { "sk07", 103 }, { "sk08", 104 }, { "lt00", 73 },
	{ "lt01", 74 }, { "rq00", 75 }, { "ve00", 76 }, { "ve01", 77 }, { "ve02", 78 }, { "gh00", 79 },
	{ "gh01", 80 }, { "gh02", 81 }, { "ca00", 85 }, { "ca01", 86 }, { "ca02", 87 }, { "pd00", 88 },
	{ "nd00", 89 }, { "hw00", 90 }, { "hw01", 91 }, { "sp00", 102 }, { "sp01", 106 }, { "sp02", 107 },
	{ "sp03", 108 }, { "sp04", 109 }, { "sp05", 110 }, { "sp06", 112 }, { "sp07", 114 }, { "sp10", 115 },
	{ "sp11", 111 }, { "sp12", 117 }, { "sp13", 118 }, { "sp14", 119 }, { "sp15", 120 }, { "ds00", 113 }
};
static int sgnItemModCodes = arrsize(sgtItemModCodes);

static BOOKSPELL sgtSpellFuncConversionTbl[] =
{
	{ 543388521, 543908457, 0, 217, 218 },
	{ 544762981, 0, 1, -1, -1 },
	{ 543322728, 0, 2, -1, -1 },
	{ 543388532, 543908468, 3, 219, 220 },
	{ 544436342, 0, 4, -1, -1 },
	{ 543977590, 0, 5, -1, -1 },
	{ 544436345, 0, 6, -1, -1 },
	{ 543977593, 0, 7, -1, -1 },
	{ 544437874, 0, 8, -1, -1 },
	{ 543979122, 0, 9, -1, -1 },
	{ 544435575, 0, 10, -1, -1 },
	{ 543976823, 0, 11, -1, -1 },
	{ 544763746, 0, 12, -1, -1 },
	{ 540110952, 0, 13, -1, -1 },
	{ 540176488, 0, 14, -1, -1 },
	{ 540242024, 0, 15, -1, -1 },
	{ 540307560, 0, 16, -1, -1 },
	{ 540373096, 0, 17, -1, -1 },
	{ 540110957, 0, 18, -1, -1 },
	{ 540176493, 0, 19, -1, -1 },
	{ 540242029, 0, 20, -1, -1 },
	{ 540307565, 0, 21, -1, -1 },
	{ 540373101, 0, 22, -1, -1 },
};
static int sgnSpellFuncConversionTblSize = arrsize(sgtSpellFuncConversionTbl);

static GEMCONVERSION sgtGemConversionTbl[] =
{
	{ 544629607, 0 }, { 544630375, 1 }, { 544633703, 2 }, { 544635495, 3 }, { 544632935, 4 },
	{ 543318887, 5 }, { 543319655, 6 }, { 543322983, 7 }, { 543321191, 8 }, { 543322215, 9 },
	{ 543646567, 10 }, { 543647335, 11 }, { 543650663, 12 }, { 543648871, 13 }, { 543649895, 14 },
	{ 544367463, 15 }, { 544368231, 16 }, { 544371559, 17 }, { 544369767, 18 }, { 544370791, 19 },
	{ 544695143, 20 }, { 544695911, 21 }, { 544699239, 22 }, { 544697447, 23 }, { 544698471, 24 },
	{ 544826215, 25 }, { 544826983, 26 }, { 544830311, 27 }, { 544828519, 28 }, { 544829543, 29 },
	{ 543386483, 30 }, { 543583091, 31 }, { 544566131, 32 }, { 543976307, 33 }, { 544893811, 34 },
};
static int sgnGemConversionTblSize = arrsize(sgtGemConversionTbl);

struct MAGICITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTMAGICAFFIXTXT	ptItemMods;
 	PTMAGICAFFIXTXT	ptSuffixes;
 	PTMAGICAFFIXTXT	ptPrefixes;
};
typedef struct MAGICITEMMODSDATATBLDESC MAGICITEMMODSDATATBLDESC;
struct RAREITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTRAREAFFIXTXT	ptItemMods;
 	PTRAREAFFIXTXT	ptSuffixes;
 	PTRAREAFFIXTXT	ptPrefixes;
};
typedef struct RAREITEMMODSDATATBLDESC RAREITEMMODSDATATBLDESC;
struct UNIQUEITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTUNIQUEITEMSTXT	ptItemMods;
};
typedef struct UNIQUEITEMMODSDATATBLDESC UNIQUEITEMMODSDATATBLDESC;
struct SETITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTSETITEMSTXT	ptItemMods;
};
typedef struct SETITEMMODSDATATBLDESC SETITEMMODSDATATBLDESC;
struct HIQUALITYITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTQUALITYITEMSTXT	ptItemMods;
};
typedef struct HIQUALITYITEMMODSDATATBLDESC HIQUALITYITEMMODSDATATBLDESC;
struct GEMITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTGEMSTXT	ptItemMods;
};
typedef struct GEMITEMMODSDATATBLDESC GEMITEMMODSDATATBLDESC;
struct BOOKITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTBOOKSTXT	ptItemMods;
};
typedef struct BOOKITEMMODSDATATBLDESC BOOKITEMMODSDATATBLDESC;
struct LOWQUALITYITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTLOWQUALITYITEMSTXT	ptItemMods;
};
typedef struct LOWQUALITYITEMMODSDATATBLDESC LOWQUALITYITEMMODSDATATBLDESC;
struct ITEMRATIODATATBLDESC
{
 	int			nSize;
 	PTITEMRATIOTXT	ptItemMods;
};
typedef struct ITEMRATIODATATBLDESC ITEMRATIODATATBLDESC;

static void __fastcall ItemTblsResolveMagicMods(PTITEMMODTXT ptProperty);

struct ITEMSTATSDATATBLDESC
{
 	int			nSize;
 	PTITEMSTXT	ptItemStats;
 	PTITEMSTXT	ptWeaponsStart;
 	int			nWeapons;
 	PTITEMSTXT	ptArmorStart;
 	int			nArmor;
 	PTITEMSTXT	ptMiscStart;
 	int			nMisc;
 	WORD		*pwIndexOldToCurrent;
};
typedef struct ITEMSTATSDATATBLDESC ITEMSTATSDATATBLDESC;

struct ITEMCODENODE
{
 	PTITEMSTXT	ptItemStats;
 	DWORD		dwCode;
 	struct ITEMCODENODE	*ptLower;
 	struct ITEMCODENODE	*ptHigher;
};
typedef struct ITEMCODENODE ITEMCODENODE, *PTITEMCODENODE;
static ITEMSTATSDATATBLDESC sgtItemStatsDataTblDesc = { 0 };
static GEMITEMMODSDATATBLDESC sgtGemItemModsDataTblDesc = { 0 };
static LOWQUALITYITEMMODSDATATBLDESC sgtLowQualityItemModsDataTblDesc = { 0 };
static BOOKITEMMODSDATATBLDESC sgtBookItemModsDataTblDesc = { 0 };
static RAREITEMMODSDATATBLDESC sgtRareItemModsDataTblDesc = { 0 };
int gnItemStatCost = 0;
PTITEMSTATCOSTTXT gptItemStatCostTxt = NULL;
static ITEMRATIODATATBLDESC sgtItemRatioDataTblDesc = { 0 };
static SETITEMMODSDATATBLDESC sgtSetItemModsDataTblDesc = { 0 };
static UNIQUEITEMMODSDATATBLDESC sgtUniqueItemModsDataTblDesc = { 0 };
struct GAMBLEDATATBLDESC
{
 	int			nSize;
 	int			*pnItems;
 	int			anLevelStart[100];
};
typedef struct GAMBLEDATATBLDESC GAMBLEDATATBLDESC;
static GAMBLEDATATBLDESC sgtGambleDataTblDesc = { 0 };
static MAGICITEMMODSDATATBLDESC sgtMagicItemModsDataTblDesc = { 0 };
static HIQUALITYITEMMODSDATATBLDESC sgtHiqualityItemModsDataTblDesc = { 0 };
PTITEMCODENODE gptItemCodeTree = NULL;
static __inline void __fastcall ItemTblsInsertCodeNode(PTITEMCODENODE *pptLink, PTITEMCODENODE ptNode);
static __inline void ItemTblsSetSpellOffset(PTITEMSTXT ptStats)
{
	DWORD i;

#line 384
	D2ASSERT(ptStats);
#line 385
	D2ASSERT(sgnSpellFuncConversionTblSize == NUM_SPELLFUNCOFFSETS);
	ptStats->spelloffset = -1;
	for (i = 0; i < (DWORD)sgnSpellFuncConversionTblSize; i++)
	{
		if (ptStats->code == sgtSpellFuncConversionTbl[i].dwScrollSpellCode || ptStats->code == sgtSpellFuncConversionTbl[i].dwBookSpellCode)
			ptStats->spelloffset = sgtSpellFuncConversionTbl[i].nSpellOffset;
	}
}

static __inline void ItemTblsSetGemOffset(PTITEMSTXT ptStats)
{
	DWORD i;

#line 404
	D2ASSERT(ptStats);
#line 405
	D2ASSERT(sgnGemConversionTblSize == NUM_GEMOFFSETS);
	ptStats->gemoffset = -1;
	for (i = 0; i < (DWORD)sgnGemConversionTblSize; i++)
	{
		if (ptStats->code == sgtGemConversionTbl[i].dwCode)
			ptStats->gemoffset = sgtGemConversionTbl[i].nGemOffset;
	}
}

static __inline void ItemTblsAddCodeNode(DWORD dwItem)
{
	PTITEMCODENODE ptNode;

#line 2521
	ptNode = (PTITEMCODENODE)D2ALLOCPOOL(NULL, sizeof(ITEMCODENODE));
	ptNode->ptItemStats = &sgtItemStatsDataTblDesc.ptItemStats[dwItem];
	ptNode->dwCode = ptNode->ptItemStats->code;
	ptNode->ptLower = NULL;
	ptNode->ptHigher = NULL;
	ItemTblsInsertCodeNode(&gptItemCodeTree, ptNode);
}

static __inline void ItemTblsSetName(int nItem)
{
	char szCode[4];

	memset(sgtItemStatsDataTblDesc.ptItemStats[nItem].wszName, 0, 64);
	szCode[0] = ((char *)&sgtItemStatsDataTblDesc.ptItemStats[nItem].code)[0] == ' ' ? 0 : ((char *)&sgtItemStatsDataTblDesc.ptItemStats[nItem].code)[0];
	szCode[1] = ((char *)&sgtItemStatsDataTblDesc.ptItemStats[nItem].code)[1] == ' ' ? 0 : ((char *)&sgtItemStatsDataTblDesc.ptItemStats[nItem].code)[1];
	szCode[2] = ((char *)&sgtItemStatsDataTblDesc.ptItemStats[nItem].code)[2] == ' ' ? 0 : ((char *)&sgtItemStatsDataTblDesc.ptItemStats[nItem].code)[2];
	szCode[3] = 0;
	(void)D2LangUnicodestrncpy(sgtItemStatsDataTblDesc.ptItemStats[nItem].wszName, StrGetStringByKey(szCode), 64);
}

void __fastcall ItemTblsLoadItems(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "version", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTXT, version), NULL },
		{ "compactsave", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, compactsave), NULL },
		{ "type", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, type), NULL },
		{ "completed", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, completed), NULL },
		{ "bodyloc1", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, bodyloc1), NULL },
		{ "bodyloc2", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, bodyloc2), NULL },
		{ "throwable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, throwable), NULL },
		{ "hit class", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bHitClass), NULL },
		{ "code", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, code), NULL },
		{ "alternategfx", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, alternategfx), NULL },
		{ "spawnable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, spawnable), NULL },
		{ "rarity", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, rarity), NULL },
		{ "level", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, level), NULL },
		{ "mindam", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, mindam), NULL },
		{ "maxdam", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, maxdam), NULL },
		{ "2handmindam", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bTwoHandMinDam), NULL },
		{ "2handmaxdam", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bTwoHandMaxDam), NULL },
		{ "minmisdam", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, minmisdam), NULL },
		{ "maxmisdam", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, maxmisdam), NULL },
		{ "minac", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, minac), NULL },
		{ "maxac", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, maxac), NULL },
		{ "block", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, block), NULL },
		{ "absorbs", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, absorbs), NULL },
		{ "rangeadder", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, rangeadder), NULL },
		{ "speed", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, speed), NULL },
		{ "strbonus", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, strbonus), NULL },
		{ "dexbonus", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, dexbonus), NULL },
		{ "reqstr", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, reqstr), NULL },
		{ "reqdex", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, reqdex), NULL },
		{ "invwidth", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, invwidth), NULL },
		{ "invheight", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, invheight), NULL },
		{ "stackable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, stackable), NULL },
		{ "minstack", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, minstack), NULL },
		{ "maxstack", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, maxstack), NULL },
		{ "flippyfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, flippyfile), NULL },
		{ "invfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, invfile), NULL },
		{ "uniqueinvfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, uniqueinvfile), NULL },
		{ "durability", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, durability), NULL },
		{ "nodurability", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, nodurability), NULL },
		{ "missile", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, missile), NULL },
		{ "component", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, component), NULL },
		{ "cost", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, cost), NULL },
		{ "ubercode", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, ubercode), NULL },
		{ "wclass", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, wclass), NULL },
		{ "2handedwclass", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, dwTwoHandedWClass), NULL },
		{ "1or2handed", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bOneOrTwoHanded), NULL },
		{ "name", EXCEL_TYPE_STRING, 63, offsetof(ITEMSTXT, name), NULL },
		{ "BetterGem", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, BetterGem), NULL },
		{ "rArm", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, rArm), NULL },
		{ "lArm", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, lArm), NULL },
		{ "torso", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, torso), NULL },
		{ "legs", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, legs), NULL },
		{ "rspad", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, rspad), NULL },
		{ "lspad", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, lspad), NULL },
		{ "2handed", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, bTwoHanded), NULL },
		{ "useable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, useable), NULL },
		{ "subtype", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, subtype), NULL },
		{ "sound", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, sound), NULL },
		{ "unique", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, unique), NULL },
		{ "quest", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, quest), NULL },
		{ "transparent", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, transparent), NULL },
		{ "transtbl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, transtbl), NULL },
		{ "lightradius", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, lightradius), NULL },
		{ "belt", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, belt), NULL },
		{ "autobelt", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, autobelt), NULL },
		{ "missiletype", EXCEL_TYPE_WORD, 0, offsetof(ITEMSTXT, missiletype), NULL },
		{ "spellicon", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, spellicon), NULL },
		{ "durwarning", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, durwarning), NULL },
		{ "qntwarning", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, qntwarning), NULL },
		{ "hasinv", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, hasinv), NULL },
		{ "gemsockets", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, gemsockets), NULL },
		{ "gemoffset", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, gemoffset), NULL },
		{ "SkipName", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, SkipName), NULL },
		{ "bitfield1", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, bitfield1), NULL },
		{ "CharsiMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[2]), NULL },
		{ "CharsiMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[2]), NULL },
		{ "CharsiMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[2]), NULL },
		{ "CharsiMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[2]), NULL },
		{ "CharsiMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[2]), NULL },
		{ "GheedMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[1]), NULL },
		{ "GheedMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[1]), NULL },
		{ "GheedMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[1]), NULL },
		{ "GheedMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[1]), NULL },
		{ "GheedMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[1]), NULL },
		{ "AkaraMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[0]), NULL },
		{ "AkaraMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[0]), NULL },
		{ "AkaraMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[0]), NULL },
		{ "AkaraMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[0]), NULL },
		{ "AkaraMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[0]), NULL },
		{ "FaraMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[3]), NULL },
		{ "FaraMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[3]), NULL },
		{ "FaraMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[3]), NULL },
		{ "FaraMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[3]), NULL },
		{ "FaraMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[3]), NULL },
		{ "LysanderMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[4]), NULL },
		{ "LysanderMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[4]), NULL },
		{ "LysanderMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[4]), NULL },
		{ "LysanderMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[4]), NULL },
		{ "LysanderMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[4]), NULL },
		{ "DrognanMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[5]), NULL },
		{ "DrognanMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[5]), NULL },
		{ "DrognanMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[5]), NULL },
		{ "DrognanMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[5]), NULL },
		{ "DrognanMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[5]), NULL },
		{ "HraltiMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[6]), NULL },
		{ "HraltiMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[6]), NULL },
		{ "HraltiMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[6]), NULL },
		{ "HraltiMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[6]), NULL },
		{ "HraltiMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[6]), NULL },
		{ "AlkorMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[7]), NULL },
		{ "AlkorMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[7]), NULL },
		{ "AlkorMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[7]), NULL },
		{ "AlkorMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[7]), NULL },
		{ "AlkorMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[7]), NULL },
		{ "OrmusMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[8]), NULL },
		{ "OrmusMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[8]), NULL },
		{ "OrmusMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[8]), NULL },
		{ "OrmusMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[8]), NULL },
		{ "OrmusMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[8]), NULL },
		{ "ElzixMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[9]), NULL },
		{ "ElzixMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[9]), NULL },
		{ "ElzixMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[9]), NULL },
		{ "ElzixMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[9]), NULL },
		{ "ElzixMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[9]), NULL },
		{ "AshearaMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[10]), NULL },
		{ "AshearaMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[10]), NULL },
		{ "AshearaMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[10]), NULL },
		{ "AshearaMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[10]), NULL },
		{ "AshearaMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[10]), NULL },
		{ "CainMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[11]), NULL },
		{ "CainMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[11]), NULL },
		{ "CainMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[11]), NULL },
		{ "CainMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[11]), NULL },
		{ "CainMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[11]), NULL },
		{ "HalbuMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[12]), NULL },
		{ "HalbuMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[12]), NULL },
		{ "HalbuMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[12]), NULL },
		{ "HalbuMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[12]), NULL },
		{ "HalbuMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[12]), NULL },
		{ "JamellaMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[13]), NULL },
		{ "JamellaMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[13]), NULL },
		{ "JamellaMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[13]), NULL },
		{ "JamellaMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[13]), NULL },
		{ "JamellaMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[13]), NULL },
		{ "MalahMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[14]), NULL },
		{ "MalahMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[14]), NULL },
		{ "MalahMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[14]), NULL },
		{ "MalahMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[14]), NULL },
		{ "MalahMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[14]), NULL },
		{ "LarzukMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[15]), NULL },
		{ "LarzukMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[15]), NULL },
		{ "LarzukMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[15]), NULL },
		{ "LarzukMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[15]), NULL },
		{ "LarzukMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[15]), NULL },
		{ "DrehyaMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min[16]), NULL },
		{ "DrehyaMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max[16]), NULL },
		{ "DrehyaMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin[16]), NULL },
		{ "DrehyaMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax[16]), NULL },
		{ "DrehyaMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl[16]), NULL },
		{ "Transmogrify", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, Transmogrify), NULL },
		{ "TMogType", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, TMogType), NULL },
		{ "TMogMin", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, TMogMin), NULL },
		{ "TMogMax", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, TMogMax), NULL },
		{ "Transform", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Transform), NULL },
		{ "InvTrans", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, InvTrans), NULL },
		{ "NightmareUpgrade", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, NightmareUpgrade), NULL },
		{ "HellUpgrade", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, HellUpgrade), NULL },
		{ "PermStoreItem", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, PermStoreItem), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTITEMSTXT ptWeapons;
	PTITEMSTXT ptArmor;
	PTITEMSTXT ptMisc;
	PTITEMSTXT ptItems;
	PTITEMSTXT ptStats;
	int nOld;
	int i;

	ptWeapons = (PTITEMSTXT)DataTblsAllocAndTokenize(hArchive, "weapons", tDesc, &sgtItemStatsDataTblDesc.nWeapons, sizeof(ITEMSTXT));
	ptArmor = (PTITEMSTXT)DataTblsAllocAndTokenize(hArchive, "armor", tDesc, &sgtItemStatsDataTblDesc.nArmor, sizeof(ITEMSTXT));
	ptMisc = (PTITEMSTXT)DataTblsAllocAndTokenize(hArchive, "misc", tDesc, &sgtItemStatsDataTblDesc.nMisc, sizeof(ITEMSTXT));
	sgtItemStatsDataTblDesc.nSize = sgtItemStatsDataTblDesc.nWeapons + sgtItemStatsDataTblDesc.nArmor + sgtItemStatsDataTblDesc.nMisc;
#line 647
	sgtItemStatsDataTblDesc.ptItemStats = (PTITEMSTXT)D2ALLOCPOOL(NULL, sgtItemStatsDataTblDesc.nSize * sizeof(ITEMSTXT));
	ptItems = sgtItemStatsDataTblDesc.ptItemStats;
	sgtItemStatsDataTblDesc.ptWeaponsStart = ptItems;
	memcpy(ptItems, ptWeapons, sgtItemStatsDataTblDesc.nWeapons * sizeof(ITEMSTXT));
	ptStats = &ptItems[sgtItemStatsDataTblDesc.nWeapons];
	sgtItemStatsDataTblDesc.ptArmorStart = ptStats;
	memcpy(ptStats, ptArmor, sgtItemStatsDataTblDesc.nArmor * sizeof(ITEMSTXT));
	ptStats += sgtItemStatsDataTblDesc.nArmor;
	sgtItemStatsDataTblDesc.ptMiscStart = ptStats;
	memcpy(ptStats, ptMisc, sgtItemStatsDataTblDesc.nMisc * sizeof(ITEMSTXT));
	DataTblsFreeBlock(ptWeapons);
	DataTblsFreeBlock(ptArmor);
	DataTblsFreeBlock(ptMisc);
#line 670
	sgtItemStatsDataTblDesc.pwIndexOldToCurrent = (WORD *)D2ALLOCPOOL(NULL, sgtItemStatsDataTblDesc.nSize * sizeof(WORD));
	memset(sgtItemStatsDataTblDesc.pwIndexOldToCurrent, 0, sgtItemStatsDataTblDesc.nSize * sizeof(WORD));
	nOld = 0;
	for (i = 0, ptStats = sgtItemStatsDataTblDesc.ptItemStats; i < sgtItemStatsDataTblDesc.nSize; ptStats++, i++)
	{
		if (ptStats->version == 0)
			sgtItemStatsDataTblDesc.pwIndexOldToCurrent[nOld++] = (WORD)i;
	}
	for (i = 0; i < sgtItemStatsDataTblDesc.nSize; i++)
		ItemTblsSetName(i);
	for (i = 0; i < sgtItemStatsDataTblDesc.nMisc; i++)
	{
		ItemTblsSetSpellOffset(&sgtItemStatsDataTblDesc.ptMiscStart[i]);
		ItemTblsSetGemOffset(&sgtItemStatsDataTblDesc.ptMiscStart[i]);
	}
	for (i = 0; i < sgtItemStatsDataTblDesc.nSize; i++)
		ItemTblsAddCodeNode(i);
}

static __inline void __fastcall ItemTblsFreeCodeNode(PTITEMCODENODE ptNode);

void __fastcall ItemTblsFreeItems(void)
{
	PTITEMSTXT ptStats;

	if (gptItemCodeTree)
		ItemTblsFreeCodeNode(gptItemCodeTree);
	ptStats = sgtItemStatsDataTblDesc.ptItemStats;
	gptItemCodeTree = NULL;
	if (ptStats)
	{
#line 726
		D2FREEPOOL(NULL, ptStats);
	}
	if (sgtItemStatsDataTblDesc.pwIndexOldToCurrent)
	{
#line 729
		D2FREEPOOL(NULL, sgtItemStatsDataTblDesc.pwIndexOldToCurrent);
	}
	sgtItemStatsDataTblDesc.ptItemStats = NULL;
}

ITEMSTATSDATATBLDESC * __fastcall ItemTblsGetItemStatsDesc(void)
{
	return &sgtItemStatsDataTblDesc;
}

DWORD __stdcall ItemTblsGetItemIndex(int nIndex)
{
#line 755
	D2ASSERT(nIndex < (int) sgtItemStatsDataTblDesc.nSize);
#line 756
	D2ASSERT(nIndex >= 0);
#line 758
	D2ASSERT(sgtItemStatsDataTblDesc.pwIndexOldToCurrent);
	return sgtItemStatsDataTblDesc.pwIndexOldToCurrent[nIndex];
}

PTITEMSTXT __stdcall ItemTblsGetItemStats(DWORD nIndex)
{
	if ((int)nIndex >= sgtItemStatsDataTblDesc.nSize)
		return NULL;
#line 780
	D2ASSERT(sgtItemStatsDataTblDesc.ptItemStats);
	return &sgtItemStatsDataTblDesc.ptItemStats[nIndex];
}

PTITEMSTXT __stdcall ItemTblsFindItemByCode(DWORD dwCode, int *pnIndex)
{
	PTITEMCODENODE ptNode;
	PTITEMSTXT ptStats;

	ptNode = gptItemCodeTree;
	while (ptNode)
	{
		if (dwCode == ptNode->dwCode)
		{
			ptStats = ptNode->ptItemStats;
			if (ptStats)
			{
				*pnIndex = ptStats - sgtItemStatsDataTblDesc.ptItemStats;
				return ptStats;
			}
			break;
		}
		if (dwCode < ptNode->dwCode)
			ptNode = ptNode->ptLower;
		else if (dwCode > ptNode->dwCode)
			ptNode = ptNode->ptHigher;
	}
	*pnIndex = 0;
	return NULL;
}

int __stdcall ItemTblsFindItemIndexByCode(DWORD dwCode)
{
	PTITEMCODENODE ptNode;
	PTITEMSTXT ptStats;

	ptNode = gptItemCodeTree;
	while (ptNode)
	{
		if (dwCode == ptNode->dwCode)
		{
			ptStats = ptNode->ptItemStats;
			if (!ptStats)
				return -1;
			return ptStats - sgtItemStatsDataTblDesc.ptItemStats;
		}
		if (dwCode < ptNode->dwCode)
			ptNode = ptNode->ptLower;
		else if (dwCode > ptNode->dwCode)
			ptNode = ptNode->ptHigher;
	}
	return -1;
}

void __fastcall ItemTblsLoadMagicAffixes(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "name", EXCEL_TYPE_STRING, 31, offsetof(MAGICAFFIXTXT, name), NULL },
		{ "spawnable", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, spawnable), NULL },
		{ "level", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, level), NULL },
		{ "group", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, group), NULL },
		{ "version", EXCEL_TYPE_WORD, 0, offsetof(MAGICAFFIXTXT, version), NULL },
		{ "nummods", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, nummods), NULL },
		{ "mod1code", EXCEL_TYPE_STRING, 4, offsetof(MAGICAFFIXTXT, mod[0].code), NULL },
		{ "mod2code", EXCEL_TYPE_STRING, 4, offsetof(MAGICAFFIXTXT, mod[1].code), NULL },
		{ "mod3code", EXCEL_TYPE_STRING, 4, offsetof(MAGICAFFIXTXT, mod[2].code), NULL },
		{ "Armor", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, Armor), NULL },
		{ "Weapon", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, Weapon), NULL },
		{ "Shield", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, Shield), NULL },
		{ "Scepter", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, Scepter), NULL },
		{ "Wand", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, Wand), NULL },
		{ "Staff", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, Staff), NULL },
		{ "Bow", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, Bow), NULL },
		{ "Boots", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, Boots), NULL },
		{ "Gloves", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, Gloves), NULL },
		{ "Belt", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, Belt), NULL },
		{ "Ring", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, Ring), NULL },
		{ "Amulet", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, Amulet), NULL },
		{ "mod1param", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[0].param), NULL },
		{ "mod1min", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[0].min), NULL },
		{ "mod1max", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[0].max), NULL },
		{ "mod2param", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[1].param), NULL },
		{ "mod2min", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[1].min), NULL },
		{ "mod2max", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[1].max), NULL },
		{ "mod3param", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[2].param), NULL },
		{ "mod3min", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[2].min), NULL },
		{ "mod3max", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[2].max), NULL },
		{ "transform", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, transform), NULL },
		{ "transformcolor", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, transformcolor), NULL },
		{ "divide", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, divide), NULL },
		{ "multiply", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, multiply), NULL },
		{ "add", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, add), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	int nSuffixes;
	int nPrefixes;
	PTMAGICAFFIXTXT ptSuffixes;
	PTMAGICAFFIXTXT ptPrefixes;
	PTMAGICAFFIXTXT ptMods;
	PTITEMMODTXT ptMod;
	void *pString;
	int i;
	DWORD j;

	ptSuffixes = (PTMAGICAFFIXTXT)DataTblsAllocAndTokenize(hArchive, "magicsuffix", tDesc, &nSuffixes, sizeof(MAGICAFFIXTXT));
	ptPrefixes = (PTMAGICAFFIXTXT)DataTblsAllocAndTokenize(hArchive, "magicprefix", tDesc, &nPrefixes, sizeof(MAGICAFFIXTXT));
	sgtMagicItemModsDataTblDesc.nSize = nPrefixes + nSuffixes;
#line 952
	sgtMagicItemModsDataTblDesc.ptItemMods = (PTMAGICAFFIXTXT)D2ALLOCPOOL(NULL, sgtMagicItemModsDataTblDesc.nSize * sizeof(MAGICAFFIXTXT));
	sgtMagicItemModsDataTblDesc.ptSuffixes = sgtMagicItemModsDataTblDesc.ptItemMods;
	memcpy(sgtMagicItemModsDataTblDesc.ptSuffixes, ptSuffixes, nSuffixes * sizeof(MAGICAFFIXTXT));
	sgtMagicItemModsDataTblDesc.ptPrefixes = &sgtMagicItemModsDataTblDesc.ptSuffixes[nSuffixes];
	memcpy(sgtMagicItemModsDataTblDesc.ptPrefixes, ptPrefixes, nPrefixes * sizeof(MAGICAFFIXTXT));
	DataTblsFreeBlock(ptSuffixes);
	DataTblsFreeBlock(ptPrefixes);
	pString = NULL;
	for (i = 0; i < sgtMagicItemModsDataTblDesc.nSize; i++)
		sgtMagicItemModsDataTblDesc.ptItemMods[i].wNameString = StrGetStringIdByKey(sgtMagicItemModsDataTblDesc.ptItemMods[i].name, &pString);
	for (i = 0; i < sgtMagicItemModsDataTblDesc.nSize; i++)
	{
		ptMods = &sgtMagicItemModsDataTblDesc.ptItemMods[i];
#line 868
		D2ASSERT(ptMods);
		ptMod = ptMods->mod;
		for (j = 0; j < ptMods->nummods; j++, ptMod++)
			ItemTblsResolveMagicMods(ptMod);
	}
}

static void __fastcall ItemTblsResolveMagicMods(PTITEMMODTXT ptProperty)
{
	BOOL fFound;
	DWORD k;

#line 844
	D2ASSERT(ptProperty);
	ptProperty->nModOffset = -1;
	fFound = FALSE;
	for (k = 0; k < (DWORD)sgnItemModCodes; k++)
	{
		if (_stricmp(ptProperty->code, sgtItemModCodes[k].pszCode) == 0)
		{
			ptProperty->nModOffset = sgtItemModCodes[k].nModOffset;
			fFound = TRUE;
			break;
		}
	}
	if (ptProperty->code[0] != '\0' && fFound == FALSE)
	{
#line 857
		D2ASSERT(fFound);
	}
}

void __fastcall ItemTblsFreeMagicAffixes(void)
{
	if (sgtMagicItemModsDataTblDesc.ptItemMods)
	{
#line 980
		D2FREEPOOL(NULL, sgtMagicItemModsDataTblDesc.ptItemMods);
	}
	sgtMagicItemModsDataTblDesc.ptItemMods = NULL;
}

MAGICITEMMODSDATATBLDESC * __fastcall ItemTblsGetMagicAffixDesc(void)
{
	return &sgtMagicItemModsDataTblDesc;
}

PTMAGICAFFIXTXT __stdcall ItemTblsGetMagicAffix(int nIndex)
{
	PTMAGICAFFIXTXT ptRow;

	if (nIndex < sgtMagicItemModsDataTblDesc.nSize && nIndex != -1)
	{
#line 1000
		D2ASSERT(sgtMagicItemModsDataTblDesc.ptItemMods);
		ptRow = sgtMagicItemModsDataTblDesc.ptItemMods + nIndex;
#line 1001
		D2ASSERT((sgtMagicItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

void __fastcall ItemTblsLoadRareAffixes(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Armor", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Armor), NULL },
		{ "Helm", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Helm), NULL },
		{ "Shield", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Shield), NULL },
		{ "Sword", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Sword), NULL },
		{ "Axe", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Axe), NULL },
		{ "Mace", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Mace), NULL },
		{ "Spear", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Spear), NULL },
		{ "Scepter", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Scepter), NULL },
		{ "Wand", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Wand), NULL },
		{ "Staff", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Staff), NULL },
		{ "Bow", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Bow), NULL },
		{ "Boots", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Boots), NULL },
		{ "Gloves", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Gloves), NULL },
		{ "Belt", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Belt), NULL },
		{ "Ring", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Ring), NULL },
		{ "Amulet", EXCEL_TYPE_BYTE, 0, offsetof(RAREAFFIXTXT, Amulet), NULL },
		{ "divide", EXCEL_TYPE_DWORD, 0, offsetof(RAREAFFIXTXT, divide), NULL },
		{ "multiply", EXCEL_TYPE_DWORD, 0, offsetof(RAREAFFIXTXT, multiply), NULL },
		{ "add", EXCEL_TYPE_DWORD, 0, offsetof(RAREAFFIXTXT, add), NULL },
		{ "name", EXCEL_TYPE_STRING, 31, offsetof(RAREAFFIXTXT, name), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	int nSuffixes;
	int nPrefixes;
	PTRAREAFFIXTXT ptSuffixes;
	PTRAREAFFIXTXT ptPrefixes;
	void *pString;
	int i;

	ptSuffixes = (PTRAREAFFIXTXT)DataTblsAllocAndTokenize(hArchive, "raresuffix", tDesc, &nSuffixes, sizeof(RAREAFFIXTXT));
	ptPrefixes = (PTRAREAFFIXTXT)DataTblsAllocAndTokenize(hArchive, "rareprefix", tDesc, &nPrefixes, sizeof(RAREAFFIXTXT));
	sgtRareItemModsDataTblDesc.nSize = nSuffixes + nPrefixes;
#line 1048
	sgtRareItemModsDataTblDesc.ptItemMods = (PTRAREAFFIXTXT)D2ALLOCPOOL(NULL, sgtRareItemModsDataTblDesc.nSize * sizeof(RAREAFFIXTXT));
	sgtRareItemModsDataTblDesc.ptSuffixes = sgtRareItemModsDataTblDesc.ptItemMods;
	memcpy(sgtRareItemModsDataTblDesc.ptSuffixes, ptSuffixes, nSuffixes * sizeof(RAREAFFIXTXT));
	sgtRareItemModsDataTblDesc.ptPrefixes = &sgtRareItemModsDataTblDesc.ptSuffixes[nSuffixes];
	memcpy(sgtRareItemModsDataTblDesc.ptPrefixes, ptPrefixes, nPrefixes * sizeof(RAREAFFIXTXT));
	DataTblsFreeBlock(ptSuffixes);
	DataTblsFreeBlock(ptPrefixes);
	pString = NULL;
	for (i = 0; i < sgtRareItemModsDataTblDesc.nSize; i++)
		sgtRareItemModsDataTblDesc.ptItemMods[i].wNameString = StrGetStringIdByKey(sgtRareItemModsDataTblDesc.ptItemMods[i].name, &pString);
}

void __fastcall ItemTblsFreeRareAffixes(void)
{
	if (sgtRareItemModsDataTblDesc.ptItemMods)
	{
#line 1071
		D2FREEPOOL(NULL, sgtRareItemModsDataTblDesc.ptItemMods);
	}
	sgtRareItemModsDataTblDesc.ptItemMods = NULL;
}

RAREITEMMODSDATATBLDESC * __fastcall ItemTblsGetRareAffixDesc(void)
{
	return &sgtRareItemModsDataTblDesc;
}

PTRAREAFFIXTXT __stdcall ItemTblsGetRareAffix(int nIndex)
{
	PTRAREAFFIXTXT ptRow;

	if (nIndex < sgtRareItemModsDataTblDesc.nSize && nIndex != -1)
	{
#line 1091
		D2ASSERT(sgtRareItemModsDataTblDesc.ptItemMods);
		ptRow = sgtRareItemModsDataTblDesc.ptItemMods + nIndex;
#line 1092
		D2ASSERT((sgtRareItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

void __fastcall ItemTblsLoadUniqueItems(HD2ARCHIVE hArchive)
{
	PTUNIQUEITEMSTXT ptMods;
	EXCELCOLDESC tDesc[] =
	{
		{ "code", EXCEL_TYPE_CODE, 0, offsetof(UNIQUEITEMSTXT, code), NULL },
		{ "name", EXCEL_TYPE_STRING, 31, offsetof(UNIQUEITEMSTXT, name), NULL },
		{ "version", EXCEL_TYPE_WORD, 0, offsetof(UNIQUEITEMSTXT, version), NULL },
		{ "beta", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUEITEMSTXT, beta), NULL },
		{ "level", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, level), NULL },
		{ "transform", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUEITEMSTXT, transform), NULL },
		{ "invtransform", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUEITEMSTXT, invtransform), NULL },
		{ "transformcolor", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUEITEMSTXT, transformcolor), NULL },
		{ "nummods", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUEITEMSTXT, nummods), NULL },
		{ "itemmod1code", EXCEL_TYPE_STRING, 4, offsetof(UNIQUEITEMSTXT, itemmod[0].code), NULL },
		{ "itemmod2code", EXCEL_TYPE_STRING, 4, offsetof(UNIQUEITEMSTXT, itemmod[1].code), NULL },
		{ "itemmod3code", EXCEL_TYPE_STRING, 4, offsetof(UNIQUEITEMSTXT, itemmod[2].code), NULL },
		{ "itemmod4code", EXCEL_TYPE_STRING, 4, offsetof(UNIQUEITEMSTXT, itemmod[3].code), NULL },
		{ "itemmod5code", EXCEL_TYPE_STRING, 4, offsetof(UNIQUEITEMSTXT, itemmod[4].code), NULL },
		{ "itemmod6code", EXCEL_TYPE_STRING, 4, offsetof(UNIQUEITEMSTXT, itemmod[5].code), NULL },
		{ "itemmod7code", EXCEL_TYPE_STRING, 4, offsetof(UNIQUEITEMSTXT, itemmod[6].code), NULL },
		{ "itemmod8code", EXCEL_TYPE_STRING, 4, offsetof(UNIQUEITEMSTXT, itemmod[7].code), NULL },
		{ "itemmod9code", EXCEL_TYPE_STRING, 4, offsetof(UNIQUEITEMSTXT, itemmod[8].code), NULL },
		{ "itemmod10code", EXCEL_TYPE_STRING, 4, offsetof(UNIQUEITEMSTXT, itemmod[9].code), NULL },
		{ "itemmod1param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[0].param), NULL },
		{ "itemmod1min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[0].min), NULL },
		{ "itemmod1max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[0].max), NULL },
		{ "itemmod2param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[1].param), NULL },
		{ "itemmod2min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[1].min), NULL },
		{ "itemmod2max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[1].max), NULL },
		{ "itemmod3param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[2].param), NULL },
		{ "itemmod3min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[2].min), NULL },
		{ "itemmod3max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[2].max), NULL },
		{ "itemmod4param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[3].param), NULL },
		{ "itemmod4min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[3].min), NULL },
		{ "itemmod4max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[3].max), NULL },
		{ "itemmod5param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[4].param), NULL },
		{ "itemmod5min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[4].min), NULL },
		{ "itemmod5max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[4].max), NULL },
		{ "itemmod6param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[5].param), NULL },
		{ "itemmod6min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[5].min), NULL },
		{ "itemmod6max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[5].max), NULL },
		{ "itemmod7param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[6].param), NULL },
		{ "itemmod7min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[6].min), NULL },
		{ "itemmod7max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[6].max), NULL },
		{ "itemmod8param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[7].param), NULL },
		{ "itemmod8min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[7].min), NULL },
		{ "itemmod8max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[7].max), NULL },
		{ "itemmod9param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[8].param), NULL },
		{ "itemmod9min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[8].min), NULL },
		{ "itemmod9max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[8].max), NULL },
		{ "itemmod10param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[9].param), NULL },
		{ "itemmod10min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[9].min), NULL },
		{ "itemmod10max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[9].max), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	PTITEMMODTXT ptMod;
	void *pString;
	int i;
	DWORD j;

	sgtUniqueItemModsDataTblDesc.ptItemMods = (PTUNIQUEITEMSTXT)DataTblsAllocAndTokenize(hArchive, "uniqueitems", tDesc, &sgtUniqueItemModsDataTblDesc.nSize, sizeof(UNIQUEITEMSTXT));
	pString = NULL;
	for (i = 0; i < sgtUniqueItemModsDataTblDesc.nSize; i++)
	{
		sgtUniqueItemModsDataTblDesc.ptItemMods[i].wNameString = StrGetStringIdByKey(sgtUniqueItemModsDataTblDesc.ptItemMods[i].name, &pString);
		ptMods = &sgtUniqueItemModsDataTblDesc.ptItemMods[i];
#line 1101
		D2ASSERT(ptMods);
		ptMod = ptMods->itemmod;
		for (j = 0; j < ptMods->nummods; j++, ptMod++)
			ItemTblsResolveMagicMods(ptMod);
	}
}

void __fastcall ItemTblsFreeUniqueItems(void)
{
	DataTblsFreeBlock(sgtUniqueItemModsDataTblDesc.ptItemMods);
}

UNIQUEITEMMODSDATATBLDESC * __fastcall ItemTblsGetUniqueItemDesc(void)
{
	return &sgtUniqueItemModsDataTblDesc;
}

PTUNIQUEITEMSTXT __stdcall ItemTblsGetUniqueItem(int nIndex)
{
	PTUNIQUEITEMSTXT ptRow;

	if (nIndex < sgtUniqueItemModsDataTblDesc.nSize && nIndex != -1)
	{
#line 1223
		D2ASSERT(sgtUniqueItemModsDataTblDesc.ptItemMods);
		ptRow = sgtUniqueItemModsDataTblDesc.ptItemMods + nIndex;
#line 1224
		D2ASSERT((sgtUniqueItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

void __fastcall ItemTblsLoadSetItems(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "name", EXCEL_TYPE_STRING, 95, offsetof(SETITEMSTXT, name), NULL },
		{ "version", EXCEL_TYPE_WORD, 0, offsetof(SETITEMSTXT, version), NULL },
		{ "prefix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, prefix), NULL },
		{ "numitems", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, numitems), NULL },
		{ "level", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, level), NULL },
		{ "transform", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, transform), NULL },
		{ "transformcolor", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, transformcolor), NULL },
		{ "numproperties", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, numproperties), NULL },
		{ "item1", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, items[0].item), NULL },
		{ "item1suffix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, items[0].itemsuffix), NULL },
		{ "item2", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, items[1].item), NULL },
		{ "item2suffix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, items[1].itemsuffix), NULL },
		{ "item3", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, items[2].item), NULL },
		{ "item3suffix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, items[2].itemsuffix), NULL },
		{ "item4", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, items[3].item), NULL },
		{ "item4suffix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, items[3].itemsuffix), NULL },
		{ "item5", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, items[4].item), NULL },
		{ "item5suffix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, items[4].itemsuffix), NULL },
		{ "item6", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, items[5].item), NULL },
		{ "item6suffix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, items[5].itemsuffix), NULL },
		{ "propertymod1code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[0].code), NULL },
		{ "propertymod1param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[0].param), NULL },
		{ "propertymod1min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[0].min), NULL },
		{ "propertymod1max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[0].max), NULL },
		{ "propertymod2code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[1].code), NULL },
		{ "propertymod2param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[1].param), NULL },
		{ "propertymod2min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[1].min), NULL },
		{ "propertymod2max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[1].max), NULL },
		{ "propertymod3code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[2].code), NULL },
		{ "propertymod3param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[2].param), NULL },
		{ "propertymod3min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[2].min), NULL },
		{ "propertymod3max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[2].max), NULL },
		{ "propertymod4code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[3].code), NULL },
		{ "propertymod4param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[3].param), NULL },
		{ "propertymod4min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[3].min), NULL },
		{ "propertymod4max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[3].max), NULL },
		{ "propertymod5code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[4].code), NULL },
		{ "propertymod5param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[4].param), NULL },
		{ "propertymod5min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[4].min), NULL },
		{ "propertymod5max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[4].max), NULL },
		{ "propertymod6code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[5].code), NULL },
		{ "propertymod6param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[5].param), NULL },
		{ "propertymod6min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[5].min), NULL },
		{ "propertymod6max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[5].max), NULL },
		{ "propertymod7code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[6].code), NULL },
		{ "propertymod7param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[6].param), NULL },
		{ "propertymod7min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[6].min), NULL },
		{ "propertymod7max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[6].max), NULL },
		{ "propertymod8code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[7].code), NULL },
		{ "propertymod8param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[7].param), NULL },
		{ "propertymod8min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[7].min), NULL },
		{ "propertymod8max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[7].max), NULL },
		{ "propertymod9code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[8].code), NULL },
		{ "propertymod9param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[8].param), NULL },
		{ "propertymod9min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[8].min), NULL },
		{ "propertymod9max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[8].max), NULL },
		{ "propertymod10code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[9].code), NULL },
		{ "propertymod10param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[9].param), NULL },
		{ "propertymod10min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[9].min), NULL },
		{ "propertymod10max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[9].max), NULL },
		{ "propertymod11code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[10].code), NULL },
		{ "propertymod11param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[10].param), NULL },
		{ "propertymod11min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[10].min), NULL },
		{ "propertymod11max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[10].max), NULL },
		{ "propertymod12code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[11].code), NULL },
		{ "propertymod12param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[11].param), NULL },
		{ "propertymod12min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[11].min), NULL },
		{ "propertymod12max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[11].max), NULL },
		{ "propertymod13code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[12].code), NULL },
		{ "propertymod13param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[12].param), NULL },
		{ "propertymod13min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[12].min), NULL },
		{ "propertymod13max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[12].max), NULL },
		{ "propertymod14code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[13].code), NULL },
		{ "propertymod14param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[13].param), NULL },
		{ "propertymod14min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[13].min), NULL },
		{ "propertymod14max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[13].max), NULL },
		{ "propertymod15code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[14].code), NULL },
		{ "propertymod15param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[14].param), NULL },
		{ "propertymod15min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[14].min), NULL },
		{ "propertymod15max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[14].max), NULL },
		{ "propertymod16code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[15].code), NULL },
		{ "propertymod16param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[15].param), NULL },
		{ "propertymod16min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[15].min), NULL },
		{ "propertymod16max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[15].max), NULL },
		{ "propertymod17code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[16].code), NULL },
		{ "propertymod17param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[16].param), NULL },
		{ "propertymod17min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[16].min), NULL },
		{ "propertymod17max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[16].max), NULL },
		{ "propertymod18code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[17].code), NULL },
		{ "propertymod18param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[17].param), NULL },
		{ "propertymod18min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[17].min), NULL },
		{ "propertymod18max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[17].max), NULL },
		{ "propertymod19code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[18].code), NULL },
		{ "propertymod19param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[18].param), NULL },
		{ "propertymod19min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[18].min), NULL },
		{ "propertymod19max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[18].max), NULL },
		{ "propertymod20code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[19].code), NULL },
		{ "propertymod20param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[19].param), NULL },
		{ "propertymod20min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[19].min), NULL },
		{ "propertymod20max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[19].max), NULL },
		{ "propertymod21code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[20].code), NULL },
		{ "propertymod21param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[20].param), NULL },
		{ "propertymod21min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[20].min), NULL },
		{ "propertymod21max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[20].max), NULL },
		{ "propertymod22code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[21].code), NULL },
		{ "propertymod22param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[21].param), NULL },
		{ "propertymod22min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[21].min), NULL },
		{ "propertymod22max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[21].max), NULL },
		{ "propertymod23code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[22].code), NULL },
		{ "propertymod23param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[22].param), NULL },
		{ "propertymod23min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[22].min), NULL },
		{ "propertymod23max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[22].max), NULL },
		{ "propertymod24code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[23].code), NULL },
		{ "propertymod24param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[23].param), NULL },
		{ "propertymod24min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[23].min), NULL },
		{ "propertymod24max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[23].max), NULL },
		{ "propertymod25code", EXCEL_TYPE_STRING, 4, offsetof(SETITEMSTXT, propertymod[24].code), NULL },
		{ "propertymod25param", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[24].param), NULL },
		{ "propertymod25min", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[24].min), NULL },
		{ "propertymod25max", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, propertymod[24].max), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	PTSETITEMSTXT ptMods;
	WORD wString;
	void *pString;
	int i;
	int j;
	int k;

	sgtSetItemModsDataTblDesc.ptItemMods = (PTSETITEMSTXT)DataTblsAllocAndTokenize(hArchive, "setitems", tDesc, &sgtSetItemModsDataTblDesc.nSize, sizeof(SETITEMSTXT));
	pString = NULL;
	for (i = 0; i < sgtSetItemModsDataTblDesc.nSize; i++)
	{
		sgtSetItemModsDataTblDesc.ptItemMods[i].wNameString = StrGetStringIdByKey(sgtSetItemModsDataTblDesc.ptItemMods[i].name, &pString);
		wString = StrGetStringIdByKey(sgtSetItemModsDataTblDesc.ptItemMods[i].prefix, &pString);
		sgtSetItemModsDataTblDesc.ptItemMods[i].wPrefixString = wString;
		for (j = 0; j < 6; j++)
			sgtSetItemModsDataTblDesc.ptItemMods[i].items[j].wItemSuffixString = StrGetStringIdByKey(sgtSetItemModsDataTblDesc.ptItemMods[i].items[j].itemsuffix, &pString);
		ptMods = &sgtSetItemModsDataTblDesc.ptItemMods[i];
#line 1234
		D2ASSERT(ptMods);
		for (k = 0; k < 25; k++)
			ItemTblsResolveMagicMods(&ptMods->propertymod[k]);
	}
}

void __fastcall ItemTblsFreeSetItems(void)
{
	DataTblsFreeBlock(sgtSetItemModsDataTblDesc.ptItemMods);
}

SETITEMMODSDATATBLDESC * __fastcall ItemTblsGetSetItemDesc(void)
{
	return &sgtSetItemModsDataTblDesc;
}

PTSETITEMSTXT __stdcall ItemTblsGetSetItem(int nIndex)
{
	PTSETITEMSTXT ptRow;

	if (nIndex >= 0 && nIndex < sgtSetItemModsDataTblDesc.nSize)
	{
#line 1664
		D2ASSERT(sgtSetItemModsDataTblDesc.ptItemMods);
		ptRow = sgtSetItemModsDataTblDesc.ptItemMods + nIndex;
#line 1665
		D2ASSERT((sgtSetItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

void __fastcall ItemTblsLoadQualityItems(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "nummods", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, nummods), NULL },
		{ "mod1code", EXCEL_TYPE_STRING, 4, offsetof(QUALITYITEMSTXT, mod[0].code), NULL },
		{ "mod2code", EXCEL_TYPE_STRING, 4, offsetof(QUALITYITEMSTXT, mod[1].code), NULL },
		{ "mod1param", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[0].param), NULL },
		{ "mod1min", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[0].min), NULL },
		{ "mod1max", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[0].max), NULL },
		{ "mod2param", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[1].param), NULL },
		{ "mod2min", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[1].min), NULL },
		{ "mod2max", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[1].max), NULL },
		{ "effect1", EXCEL_TYPE_STRING, 31, offsetof(QUALITYITEMSTXT, effect1), NULL },
		{ "effect2", EXCEL_TYPE_STRING, 31, offsetof(QUALITYITEMSTXT, effect2), NULL },
		{ "armor", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, armor), NULL },
		{ "weapon", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, weapon), NULL },
		{ "shield", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, shield), NULL },
		{ "scepter", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, scepter), NULL },
		{ "wand", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, wand), NULL },
		{ "staff", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, staff), NULL },
		{ "bow", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, bow), NULL },
		{ "boots", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, boots), NULL },
		{ "gloves", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, gloves), NULL },
		{ "belt", EXCEL_TYPE_BYTE, 0, offsetof(QUALITYITEMSTXT, belt), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	PTQUALITYITEMSTXT ptMods;
	PTITEMMODTXT ptMod;
	void *pString;
	int i;
	DWORD j;

	sgtHiqualityItemModsDataTblDesc.ptItemMods = (PTQUALITYITEMSTXT)DataTblsAllocAndTokenize(hArchive, "qualityitems", tDesc, &sgtHiqualityItemModsDataTblDesc.nSize, sizeof(QUALITYITEMSTXT));
	pString = NULL;
	for (i = 0; i < sgtHiqualityItemModsDataTblDesc.nSize; i++)
	{
		ptMods = &sgtHiqualityItemModsDataTblDesc.ptItemMods[i];
#line 1675
		D2ASSERT(ptMods);
		ptMod = ptMods->mod;
		for (j = 0; j < ptMods->nummods; j++, ptMod++)
			ItemTblsResolveMagicMods(ptMod);
		if (sgtHiqualityItemModsDataTblDesc.ptItemMods[i].effect1[0])
			sgtHiqualityItemModsDataTblDesc.ptItemMods[i].wEffect1String = StrGetStringIdByKey(sgtHiqualityItemModsDataTblDesc.ptItemMods[i].effect1, &pString);
		if (sgtHiqualityItemModsDataTblDesc.ptItemMods[i].effect2[0])
			sgtHiqualityItemModsDataTblDesc.ptItemMods[i].wEffect2String = StrGetStringIdByKey(sgtHiqualityItemModsDataTblDesc.ptItemMods[i].effect2, &pString);
	}
}

void __fastcall ItemTblsFreeQualityItems(void)
{
	DataTblsFreeBlock(sgtHiqualityItemModsDataTblDesc.ptItemMods);
}

HIQUALITYITEMMODSDATATBLDESC * __fastcall ItemTblsGetQualityItemDesc(void)
{
	return &sgtHiqualityItemModsDataTblDesc;
}

PTQUALITYITEMSTXT __stdcall ItemTblsGetQualityItem(int nIndex)
{
	PTQUALITYITEMSTXT ptRow;

	if (nIndex < sgtHiqualityItemModsDataTblDesc.nSize && nIndex != -1)
	{
#line 1765
		D2ASSERT(sgtHiqualityItemModsDataTblDesc.ptItemMods);
		ptRow = sgtHiqualityItemModsDataTblDesc.ptItemMods + nIndex;
#line 1766
		D2ASSERT((sgtHiqualityItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

void __fastcall ItemTblsLoadGems(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "name", EXCEL_TYPE_STRING, 31, offsetof(GEMSTXT, name), NULL },
		{ "code", EXCEL_TYPE_CODE, 0, offsetof(GEMSTXT, code), NULL },
		{ "weaponmod1code", EXCEL_TYPE_STRING, 4, offsetof(GEMSTXT, weaponmod[0].code), NULL },
		{ "weaponmod2code", EXCEL_TYPE_STRING, 4, offsetof(GEMSTXT, weaponmod[1].code), NULL },
		{ "weaponmod3code", EXCEL_TYPE_STRING, 4, offsetof(GEMSTXT, weaponmod[2].code), NULL },
		{ "helmmod1code", EXCEL_TYPE_STRING, 4, offsetof(GEMSTXT, helmmod[0].code), NULL },
		{ "helmmod2code", EXCEL_TYPE_STRING, 4, offsetof(GEMSTXT, helmmod[1].code), NULL },
		{ "helmmod3code", EXCEL_TYPE_STRING, 4, offsetof(GEMSTXT, helmmod[2].code), NULL },
		{ "shieldmod1code", EXCEL_TYPE_STRING, 4, offsetof(GEMSTXT, shieldmod[0].code), NULL },
		{ "shieldmod2code", EXCEL_TYPE_STRING, 4, offsetof(GEMSTXT, shieldmod[1].code), NULL },
		{ "shieldmod3code", EXCEL_TYPE_STRING, 4, offsetof(GEMSTXT, shieldmod[2].code), NULL },
		{ "transform", EXCEL_TYPE_BYTE, 0, offsetof(GEMSTXT, transform), NULL },
		{ "nummods", EXCEL_TYPE_BYTE, 0, offsetof(GEMSTXT, bNumProperties), NULL },
		{ "weaponmod1param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[0].param), NULL },
		{ "weaponmod1min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[0].min), NULL },
		{ "weaponmod1max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[0].max), NULL },
		{ "weaponmod2param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[1].param), NULL },
		{ "weaponmod2min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[1].min), NULL },
		{ "weaponmod2max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[1].max), NULL },
		{ "weaponmod3param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[2].param), NULL },
		{ "weaponmod3min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[2].min), NULL },
		{ "weaponmod3max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[2].max), NULL },
		{ "helmmod1param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[0].param), NULL },
		{ "helmmod1min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[0].min), NULL },
		{ "helmmod1max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[0].max), NULL },
		{ "helmmod2param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[1].param), NULL },
		{ "helmmod2min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[1].min), NULL },
		{ "helmmod2max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[1].max), NULL },
		{ "helmmod3param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[2].param), NULL },
		{ "helmmod3min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[2].min), NULL },
		{ "helmmod3max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[2].max), NULL },
		{ "shieldmod1param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[0].param), NULL },
		{ "shieldmod1min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[0].min), NULL },
		{ "shieldmod1max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[0].max), NULL },
		{ "shieldmod2param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[1].param), NULL },
		{ "shieldmod2min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[1].min), NULL },
		{ "shieldmod2max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[1].max), NULL },
		{ "shieldmod3param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[2].param), NULL },
		{ "shieldmod3min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[2].min), NULL },
		{ "shieldmod3max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[2].max), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	PTGEMSTXT ptMods;
	PTITEMMODTXT ptModLists[3];
	PTITEMMODTXT ptMod;
	BOOL fFound;
	void *pString;
	int i;
	DWORD j;
	DWORD k;
	DWORD m;

	sgtGemItemModsDataTblDesc.ptItemMods = (PTGEMSTXT)DataTblsAllocAndTokenize(hArchive, "gems", tDesc, &sgtGemItemModsDataTblDesc.nSize, sizeof(GEMSTXT));
	pString = NULL;
	for (i = 0; i < sgtGemItemModsDataTblDesc.nSize; i++)
	{
		char szCode[4];

		szCode[0] = ((char *)&sgtGemItemModsDataTblDesc.ptItemMods[i].code)[0] == ' ' ? 0 : ((char *)&sgtGemItemModsDataTblDesc.ptItemMods[i].code)[0];
		szCode[1] = ((char *)&sgtGemItemModsDataTblDesc.ptItemMods[i].code)[1] == ' ' ? 0 : ((char *)&sgtGemItemModsDataTblDesc.ptItemMods[i].code)[1];
		szCode[2] = ((char *)&sgtGemItemModsDataTblDesc.ptItemMods[i].code)[2] == ' ' ? 0 : ((char *)&sgtGemItemModsDataTblDesc.ptItemMods[i].code)[2];
		szCode[3] = 0;
		sgtGemItemModsDataTblDesc.ptItemMods[i].wCodeString = StrGetStringIdByKey(szCode, &pString);
		ptMods = &sgtGemItemModsDataTblDesc.ptItemMods[i];
		ptModLists[0] = ptMods->weaponmod;
		ptModLists[1] = ptMods->helmmod;
		ptModLists[2] = ptMods->shieldmod;
#line 1783
		D2ASSERT(ptMods);
		D2ASSERT(ptMods->bNumProperties <= MAX_GEMITEM_PROPERTIES);
		for (j = 0; j < 3; j++)
		{
			for (k = 0; k < ptMods->bNumProperties; k++)
			{
				ptMod = &ptModLists[j][k];
				ptMod->nModOffset = -1;
				fFound = FALSE;
				for (m = 0; m < (DWORD)sgnItemModCodes; m++)
				{
					if (!_stricmp(ptMod->code, sgtItemModCodes[m].pszCode))
					{
						ptMod->nModOffset = sgtItemModCodes[m].nModOffset;
						fFound = TRUE;
						break;
					}
				}
				if (ptMod->code[0])
				{
#line 1800
					D2ASSERT(fFound);
				}
			}
		}
	}
}

void __fastcall ItemTblsFreeGems(void)
{
	DataTblsFreeBlock(sgtGemItemModsDataTblDesc.ptItemMods);
}

GEMITEMMODSDATATBLDESC * __fastcall ItemTblsGetGemDesc(void)
{
	return &sgtGemItemModsDataTblDesc;
}

PTGEMSTXT __stdcall ItemTblsGetGem(int nIndex)
{
	PTGEMSTXT ptRow;

	if (nIndex < sgtGemItemModsDataTblDesc.nSize && nIndex != -1)
	{
#line 1927
		D2ASSERT(sgtGemItemModsDataTblDesc.ptItemMods);
		ptRow = sgtGemItemModsDataTblDesc.ptItemMods + nIndex;
#line 1928
		D2ASSERT((sgtGemItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

void __fastcall ItemTblsLoadBooks(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "name", EXCEL_TYPE_STRING, 31, offsetof(BOOKSTXT, name), NULL },
		{ "completed", EXCEL_TYPE_BYTE, 0, offsetof(BOOKSTXT, completed), NULL },
		{ "scrollspellcode", EXCEL_TYPE_CODE, 0, offsetof(BOOKSTXT, scrollspellcode), NULL },
		{ "bookspellcode", EXCEL_TYPE_CODE, 0, offsetof(BOOKSTXT, bookspellcode), NULL },
		{ "spelloffset", EXCEL_TYPE_DWORD, 0, offsetof(BOOKSTXT, spelloffset), NULL },
		{ "skillscrolloffset", EXCEL_TYPE_DWORD, 0, offsetof(BOOKSTXT, skillscrolloffset), NULL },
		{ "skillbookoffset", EXCEL_TYPE_DWORD, 0, offsetof(BOOKSTXT, skillbookoffset), NULL },
		{ "spellicon", EXCEL_TYPE_BYTE, 0, offsetof(BOOKSTXT, spellicon), NULL },
		{ "basecost", EXCEL_TYPE_DWORD, 0, offsetof(BOOKSTXT, basecost), NULL },
		{ "costpercharge", EXCEL_TYPE_DWORD, 0, offsetof(BOOKSTXT, costpercharge), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	PTBOOKSTXT ptStats;
	void *pString;
	int i;
	DWORD j;

	sgtBookItemModsDataTblDesc.ptItemMods = (PTBOOKSTXT)DataTblsAllocAndTokenize(hArchive, "books", tDesc, &sgtBookItemModsDataTblDesc.nSize, sizeof(BOOKSTXT));
	pString = NULL;
	for (i = 0; i < sgtBookItemModsDataTblDesc.nSize; i++)
	{
		sgtBookItemModsDataTblDesc.ptItemMods[i].wNameString = StrGetStringIdByKey(sgtBookItemModsDataTblDesc.ptItemMods[i].name, &pString);
		ptStats = &sgtBookItemModsDataTblDesc.ptItemMods[i];
#line 1937
		D2ASSERT(ptStats);
		ptStats->spelloffset = -1;
		for (j = 0; j < (DWORD)sgnSpellFuncConversionTblSize; j++)
		{
			if (ptStats->scrollspellcode == sgtSpellFuncConversionTbl[j].dwScrollSpellCode)
			{
				ptStats->spelloffset = sgtSpellFuncConversionTbl[j].nSpellOffset;
				ptStats->skillscrolloffset = sgtSpellFuncConversionTbl[j].nSkillScrollOffset;
				ptStats->skillbookoffset = sgtSpellFuncConversionTbl[j].nSkillBookOffset;
			}
		}
	}
}

void __fastcall ItemTblsFreeBooks(void)
{
	DataTblsFreeBlock(sgtBookItemModsDataTblDesc.ptItemMods);
}

BOOKITEMMODSDATATBLDESC * __fastcall ItemTblsGetBookDesc(void)
{
	return &sgtBookItemModsDataTblDesc;
}

PTBOOKSTXT __stdcall ItemTblsGetBook(int nIndex)
{
	PTBOOKSTXT ptRow;

	if (nIndex < sgtBookItemModsDataTblDesc.nSize && nIndex != -1)
	{
#line 2012
		D2ASSERT(sgtBookItemModsDataTblDesc.ptItemMods);
		ptRow = sgtBookItemModsDataTblDesc.ptItemMods + nIndex;
#line 2013
		D2ASSERT((sgtBookItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

void __fastcall ItemTblsLoadLowQualityItems(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Name", EXCEL_TYPE_STRING, 31, offsetof(LOWQUALITYITEMSTXT, Name), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	void *pString;
	int i;

	sgtLowQualityItemModsDataTblDesc.ptItemMods = (PTLOWQUALITYITEMSTXT)DataTblsAllocAndTokenize(hArchive, "lowqualityitems", tDesc, &sgtLowQualityItemModsDataTblDesc.nSize, sizeof(LOWQUALITYITEMSTXT));
	pString = NULL;
	for (i = 0; i < sgtLowQualityItemModsDataTblDesc.nSize; i++)
		sgtLowQualityItemModsDataTblDesc.ptItemMods[i].wNameString = StrGetStringIdByKey(sgtLowQualityItemModsDataTblDesc.ptItemMods[i].Name, &pString);
}

void __fastcall ItemTblsFreeLowQualityItems(void)
{
	DataTblsFreeBlock(sgtLowQualityItemModsDataTblDesc.ptItemMods);
}

LOWQUALITYITEMMODSDATATBLDESC * __fastcall ItemTblsGetLowQualityItemDesc(void)
{
	return &sgtLowQualityItemModsDataTblDesc;
}

PTLOWQUALITYITEMSTXT __stdcall ItemTblsGetLowQualityItem(int nIndex)
{
	PTLOWQUALITYITEMSTXT ptRow;

	if (nIndex < sgtLowQualityItemModsDataTblDesc.nSize && nIndex != -1)
	{
#line 2064
		D2ASSERT(sgtLowQualityItemModsDataTblDesc.ptItemMods);
		ptRow = sgtLowQualityItemModsDataTblDesc.ptItemMods + nIndex;
#line 2065
		D2ASSERT((sgtLowQualityItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

PTITEMRATIOTXT __fastcall ItemTblsLoadItemRatio(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Unique", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, Unique), NULL },
		{ "UniqueDivisor", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, UniqueDivisor), NULL },
		{ "Rare", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, Rare), NULL },
		{ "RareDivisor", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, RareDivisor), NULL },
		{ "Set", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, Set), NULL },
		{ "SetDivisor", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, SetDivisor), NULL },
		{ "Magic", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, Magic), NULL },
		{ "MagicDivisor", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, MagicDivisor), NULL },
		{ "HiQuality", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, HiQuality), NULL },
		{ "HiQualityDivisor", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, HiQualityDivisor), NULL },
		{ "Normal", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, Normal), NULL },
		{ "NormalDivisor", EXCEL_TYPE_DWORD, 0, offsetof(ITEMRATIOTXT, NormalDivisor), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	sgtItemRatioDataTblDesc.ptItemMods = (PTITEMRATIOTXT)DataTblsAllocAndTokenize(hArchive, "itemratio", tDesc, &sgtItemRatioDataTblDesc.nSize, sizeof(ITEMRATIOTXT));
	return sgtItemRatioDataTblDesc.ptItemMods;
}

void __fastcall ItemTblsFreeItemRatio(void)
{
	DataTblsFreeBlock(sgtItemRatioDataTblDesc.ptItemMods);
}

ITEMRATIODATATBLDESC * __fastcall ItemTblsGetItemRatioDesc(void)
{
	return &sgtItemRatioDataTblDesc;
}

PTITEMRATIOTXT __stdcall ItemTblsGetItemRatio(DWORD dwItemClassIndex, DWORD dwUnused)
{
	int nRatioIndex;
	PTITEMRATIOTXT ptRow;

	nRatioIndex = 0;
	if (ITEMSTestUbercodeUnsetNoCheck(dwItemClassIndex))
		nRatioIndex = 1;
	if (nRatioIndex < sgtItemRatioDataTblDesc.nSize && nRatioIndex >= 0)
	{
#line 2126
		D2ASSERT(sgtItemRatioDataTblDesc.ptItemMods);
		ptRow = sgtItemRatioDataTblDesc.ptItemMods + nRatioIndex;
#line 2127
		D2ASSERT((sgtItemRatioDataTblDesc.ptItemMods + nRatioIndex));
		return ptRow;
	}
	return NULL;
}

PTITEMSTATCOSTTXT __fastcall ItemTblsLoadItemStatCost(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "divide", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, divide), NULL },
		{ "multiply", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, multiply), NULL },
		{ "add", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, add), NULL },
		{ "ItemSpecific", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, ItemSpecific), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	gptItemStatCostTxt = (PTITEMSTATCOSTTXT)DataTblsAllocAndTokenize(hArchive, "itemstatcost", tDesc, &gnItemStatCost, sizeof(ITEMSTATCOSTTXT));
	return gptItemStatCostTxt;
}

void __fastcall ItemTblsFreeItemStatCost(void)
{
	DataTblsFreeBlock(gptItemStatCostTxt);
}

PTITEMSTATCOSTTXT __stdcall ItemTblsGetItemStatCost(int nStat)
{
	if (nStat < gnItemStatCost)
		return &gptItemStatCostTxt[nStat];
	return NULL;
}

static int __cdecl ItemTblsCompareGambleLevel(const void *pA, const void *pB)
{
	if (((PTGAMBLETXT)pA)->dwLevel > ((PTGAMBLETXT)pB)->dwLevel)
		return 1;
	if (((PTGAMBLETXT)pA)->dwLevel < ((PTGAMBLETXT)pB)->dwLevel)
		return -1;
	return 0;
}

void __fastcall ItemTblsLoadGamble(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "code", EXCEL_TYPE_CODE, 0, offsetof(GAMBLETXT, code), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	PTGAMBLETXT ptGamble;
	PTITEMSTXT ptItemStats;
	int nLevel;
	int nId;
	int i;

	ptGamble = (PTGAMBLETXT)DataTblsAllocAndTokenize(hArchive, "gamble", tDesc, &sgtGambleDataTblDesc.nSize, sizeof(GAMBLETXT));
	if (sgtGambleDataTblDesc.nSize)
	{
#line 2226
		sgtGambleDataTblDesc.pnItems = (int *)D2ALLOCPOOL(NULL, sgtGambleDataTblDesc.nSize * sizeof(int));
		for (i = 0; i < sgtGambleDataTblDesc.nSize; i++)
		{
			ptItemStats = ItemTblsFindItemByCode(ptGamble[i].code, &nId);
#line 2233
			D2ASSERT(ptItemStats != NULL);
			ptGamble[i].dwLevel = ptItemStats->level;
			ptGamble[i].nIndex = nId;
		}
		qsort(ptGamble, sgtGambleDataTblDesc.nSize, sizeof(GAMBLETXT), ItemTblsCompareGambleLevel);
	}
	else
		sgtGambleDataTblDesc.pnItems = NULL;
	for (i = 0; i < sgtGambleDataTblDesc.nSize; i++)
		sgtGambleDataTblDesc.pnItems[i] = ptGamble[i].nIndex;
	sgtGambleDataTblDesc.anLevelStart[0] = 2;
	for (nLevel = 1; nLevel < 100; nLevel++)
	{
		sgtGambleDataTblDesc.anLevelStart[nLevel] = sgtGambleDataTblDesc.nSize;
		for (i = 0; i < sgtGambleDataTblDesc.nSize; i++)
		{
			if (nLevel < (int)ptGamble[i].dwLevel)
			{
				sgtGambleDataTblDesc.anLevelStart[nLevel] = i;
				break;
			}
		}
	}
	DataTblsFreeBlock(ptGamble);
}

void __fastcall ItemTblsFreeGamble(void)
{
	if (sgtGambleDataTblDesc.pnItems)
	{
#line 2276
		D2FREEPOOL(NULL, sgtGambleDataTblDesc.pnItems);
		sgtGambleDataTblDesc.pnItems = NULL;
		sgtGambleDataTblDesc.nSize = 0;
	}
}

int * __fastcall ItemTblsGetGambleItems(void)
{
	return &sgtGambleDataTblDesc.nSize;
}

static __inline void __fastcall ItemTblsInsertCodeNode(PTITEMCODENODE *pptLink, PTITEMCODENODE ptNode)
{
	if (!*pptLink)
	{
		*pptLink = ptNode;
		return;
	}
	if (ptNode->dwCode < (*pptLink)->dwCode)
		ItemTblsInsertCodeNode(&(*pptLink)->ptLower, ptNode);
	else
		ItemTblsInsertCodeNode(&(*pptLink)->ptHigher, ptNode);
}

static __inline void __fastcall ItemTblsFreeCodeNode(PTITEMCODENODE ptNode)
{
	if (ptNode->ptLower)
		ItemTblsFreeCodeNode(ptNode->ptLower);
	if (ptNode->ptHigher)
		ItemTblsFreeCodeNode(ptNode->ptHigher);
#line 2546
	D2FREEPOOL(NULL, ptNode);
}
