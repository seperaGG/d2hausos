#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\DATATBLS\\ItemTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../hell/Archive.h"
#include "DataTbls.h"
#include <stddef.h>
#include <stdlib.h>

struct BOOKSPELL
{
 	DWORD		dwScrollSpellCode;
 	DWORD		dwBookSpellCode;
 	int			nSpellOffset;
 	int			nSkillScrollOffset;
 	int			nSkillBookOffset;
};
typedef struct BOOKSPELL BOOKSPELL;

#define NUM_SPELLFUNCOFFSETS	23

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

struct RAREITEMMODSDATATBLDESC
{
 	int			nSize;
 	PTRAREAFFIXTXT	ptItemMods;
 	PTRAREAFFIXTXT	ptSuffixes;
 	PTRAREAFFIXTXT	ptPrefixes;
};
typedef struct RAREITEMMODSDATATBLDESC RAREITEMMODSDATATBLDESC;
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

struct STATSDATATBLDESC
{
 	int			nSize;
 	PTITEMSTATCOSTTXT	ptStats;
};
typedef struct STATSDATATBLDESC STATSDATATBLDESC;
struct RUNEWORDSTBLDESC
{
 	int			nSize;
 	PTRUNESTXT	ptRunes;
};
typedef struct RUNEWORDSTBLDESC RUNEWORDSTBLDESC;
struct GAMBLEDATATBLDESC
{
 	int			nSize;
 	int			*pnItems;
 	int			anLevelStart[100];
};
typedef struct GAMBLEDATATBLDESC GAMBLEDATATBLDESC;
static ITEMSTATSDATATBLDESC sgtItemStatsDataTblDesc = { 0 };
static STATSDATATBLDESC sgtStatsDataTblDesc = { 0 };
static GEMITEMMODSDATATBLDESC sgtGemItemModsDataTblDesc = { 0 };
static LOWQUALITYITEMMODSDATATBLDESC sgtLowQualityItemModsDataTblDesc = { 0 };
static BOOKITEMMODSDATATBLDESC sgtBookItemModsDataTblDesc = { 0 };
static RAREITEMMODSDATATBLDESC sgtRareItemModsDataTblDesc = { 0 };
static ITEMRATIODATATBLDESC sgtItemRatioDataTblDesc = { 0 };
static SETITEMMODSDATATBLDESC sgtSetItemModsDataTblDesc = { 0 };
static UNIQUEITEMMODSDATATBLDESC sgtUniqueItemModsDataTblDesc = { 0 };
static GAMBLEDATATBLDESC sgtGambleDataTblDesc = { 0 };
static MAGICITEMMODSDATATBLDESC sgtMagicItemModsDataTblDesc = { 0 };
static RUNEWORDSTBLDESC sgtRuneWordsTblDesc = { 0 };
static ITEMTYPESTATSTBLDESC sgtItemTypeStatsTblDesc = { 0 };
static HIQUALITYITEMMODSDATATBLDESC sgtHiqualityItemModsDataTblDesc = { 0 };
static __inline void ItemTblsSetSpellOffset(PTITEMSTXT ptStats)
{
	DWORD i;

#line 385
	D2ASSERT(ptStats);
#line 386
	D2ASSERT(sgnSpellFuncConversionTblSize == NUM_SPELLFUNCOFFSETS);
	ptStats->spelloffset = -1;
	for (i = 0; i < (DWORD)sgnSpellFuncConversionTblSize; i++)
	{
		if (ptStats->code == sgtSpellFuncConversionTbl[i].dwScrollSpellCode || ptStats->code == sgtSpellFuncConversionTbl[i].dwBookSpellCode)
			ptStats->spelloffset = sgtSpellFuncConversionTbl[i].nSpellOffset;
	}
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
		{ "type", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMSTXT, type), &sgtDataTables.ptItemTypesIndex },
		{ "hit class", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMSTXT, bHitClass), &sgtDataTables.ptHitClassIndex },
		{ "gemapplytype", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, gemapplytype), NULL },
		{ "levelreq", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, levelreq), NULL },
		{ "magic lvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, magic_lvl), NULL },
		{ "auto prefix", EXCEL_TYPE_INT, 0, offsetof(ITEMSTXT, auto_prefix), NULL },
		{ "gamble cost", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, gamble_cost), NULL },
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
		{ "spawnstack", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, spawnstack), NULL },
		{ "flippyfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, flippyfile), NULL },
		{ "invfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, invfile), NULL },
		{ "uniqueinvfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, uniqueinvfile), NULL },
		{ "setinvfile", EXCEL_TYPE_STRING, 31, offsetof(ITEMSTXT, setinvfile), NULL },
		{ "durability", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, durability), NULL },
		{ "nodurability", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, nodurability), NULL },
		{ "missile", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, missile), NULL },
		{ "component", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, component), NULL },
		{ "cost", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTXT, cost), NULL },
		{ "normcode", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, normcode), NULL },
		{ "ubercode", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, ubercode), NULL },
		{ "ultracode", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, ultracode), NULL },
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
		{ "CharsiMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 2, NULL },
		{ "CharsiMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 2, NULL },
		{ "CharsiMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 2, NULL },
		{ "CharsiMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 2, NULL },
		{ "CharsiMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 2, NULL },
		{ "GheedMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 1, NULL },
		{ "GheedMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 1, NULL },
		{ "GheedMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 1, NULL },
		{ "GheedMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 1, NULL },
		{ "GheedMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 1, NULL },
		{ "AkaraMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 0, NULL },
		{ "AkaraMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 0, NULL },
		{ "AkaraMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 0, NULL },
		{ "AkaraMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 0, NULL },
		{ "AkaraMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 0, NULL },
		{ "FaraMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 3, NULL },
		{ "FaraMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 3, NULL },
		{ "FaraMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 3, NULL },
		{ "FaraMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 3, NULL },
		{ "FaraMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 3, NULL },
		{ "LysanderMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 4, NULL },
		{ "LysanderMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 4, NULL },
		{ "LysanderMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 4, NULL },
		{ "LysanderMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 4, NULL },
		{ "LysanderMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 4, NULL },
		{ "DrognanMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 5, NULL },
		{ "DrognanMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 5, NULL },
		{ "DrognanMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 5, NULL },
		{ "DrognanMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 5, NULL },
		{ "DrognanMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 5, NULL },
		{ "HraltiMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 6, NULL },
		{ "HraltiMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 6, NULL },
		{ "HraltiMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 6, NULL },
		{ "HraltiMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 6, NULL },
		{ "HraltiMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 6, NULL },
		{ "AlkorMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 7, NULL },
		{ "AlkorMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 7, NULL },
		{ "AlkorMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 7, NULL },
		{ "AlkorMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 7, NULL },
		{ "AlkorMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 7, NULL },
		{ "OrmusMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 8, NULL },
		{ "OrmusMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 8, NULL },
		{ "OrmusMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 8, NULL },
		{ "OrmusMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 8, NULL },
		{ "OrmusMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 8, NULL },
		{ "ElzixMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 9, NULL },
		{ "ElzixMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 9, NULL },
		{ "ElzixMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 9, NULL },
		{ "ElzixMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 9, NULL },
		{ "ElzixMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 9, NULL },
		{ "AshearaMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 10, NULL },
		{ "AshearaMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 10, NULL },
		{ "AshearaMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 10, NULL },
		{ "AshearaMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 10, NULL },
		{ "AshearaMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 10, NULL },
		{ "CainMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 11, NULL },
		{ "CainMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 11, NULL },
		{ "CainMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 11, NULL },
		{ "CainMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 11, NULL },
		{ "CainMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 11, NULL },
		{ "HalbuMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 12, NULL },
		{ "HalbuMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 12, NULL },
		{ "HalbuMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 12, NULL },
		{ "HalbuMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 12, NULL },
		{ "HalbuMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 12, NULL },
		{ "JamellaMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 13, NULL },
		{ "JamellaMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 13, NULL },
		{ "JamellaMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 13, NULL },
		{ "JamellaMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 13, NULL },
		{ "JamellaMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 13, NULL },
		{ "MalahMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 14, NULL },
		{ "MalahMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 14, NULL },
		{ "MalahMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 14, NULL },
		{ "MalahMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 14, NULL },
		{ "MalahMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 14, NULL },
		{ "LarzukMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 15, NULL },
		{ "LarzukMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 15, NULL },
		{ "LarzukMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 15, NULL },
		{ "LarzukMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 15, NULL },
		{ "LarzukMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 15, NULL },
		{ "DrehyaMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Min) + 16, NULL },
		{ "DrehyaMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Max) + 16, NULL },
		{ "DrehyaMagicMin", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMin) + 16, NULL },
		{ "DrehyaMagicMax", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicMax) + 16, NULL },
		{ "DrehyaMagicLvl", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, MagicLvl) + 16, NULL },
		{ "Transmogrify", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, Transmogrify), NULL },
		{ "TMogType", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, TMogType), NULL },
		{ "TMogMin", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, TMogMin), NULL },
		{ "TMogMax", EXCEL_TYPE_OPTBYTE, 0, offsetof(ITEMSTXT, TMogMax), NULL },
		{ "Transform", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Transform), NULL },
		{ "InvTrans", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, InvTrans), NULL },
		{ "PermStoreItem", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, PermStoreItem), NULL },
		{ "NightmareUpgrade", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, NightmareUpgrade), NULL },
		{ "HellUpgrade", EXCEL_TYPE_CODE, 0, offsetof(ITEMSTXT, HellUpgrade), NULL },
		{ "Nameable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTXT, Nameable), NULL },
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
#line 657
	sgtItemStatsDataTblDesc.ptItemStats = (PTITEMSTXT)D2ALLOCPOOL(NULL, sgtItemStatsDataTblDesc.nSize * sizeof(ITEMSTXT));
	ptStats = sgtItemStatsDataTblDesc.ptItemStats;
	sgtItemStatsDataTblDesc.ptWeaponsStart = ptStats;
	memcpy(ptStats, ptWeapons, sgtItemStatsDataTblDesc.nWeapons * sizeof(ITEMSTXT));
	ptStats += sgtItemStatsDataTblDesc.nWeapons;
	sgtItemStatsDataTblDesc.ptArmorStart = ptStats;
	memcpy(ptStats, ptArmor, sgtItemStatsDataTblDesc.nArmor * sizeof(ITEMSTXT));
	ptStats += sgtItemStatsDataTblDesc.nArmor;
	sgtItemStatsDataTblDesc.ptMiscStart = ptStats;
	memcpy(ptStats, ptMisc, sgtItemStatsDataTblDesc.nMisc * sizeof(ITEMSTXT));
	DataTblsFreeBlock(ptWeapons);
	DataTblsFreeBlock(ptArmor);
	DataTblsFreeBlock(ptMisc);
#line 680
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
	}
	sgtDataTables.ptItemsIndex = ExcelIndexCreate();
	for (i = 0; i < sgtItemStatsDataTblDesc.nSize; i++)
		ExcelIndexAddCode(sgtDataTables.ptItemsIndex, sgtItemStatsDataTblDesc.ptItemStats[i].code);
}

void __fastcall ItemTblsFreeItems(void)
{
	ExcelIndexFree(sgtDataTables.ptItemsIndex);
	if (sgtItemStatsDataTblDesc.ptItemStats)
	{
#line 740
		D2FREEPOOL(NULL, sgtItemStatsDataTblDesc.ptItemStats);
	}
	if (sgtItemStatsDataTblDesc.pwIndexOldToCurrent)
	{
#line 743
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
	if (nIndex >= sgtItemStatsDataTblDesc.nSize)
		return -1;
	if (nIndex < 0)
		return -1;
#line 766
	D2ASSERT(sgtItemStatsDataTblDesc.pwIndexOldToCurrent);
	return sgtItemStatsDataTblDesc.pwIndexOldToCurrent[nIndex];
}

PTITEMSTXT __stdcall ItemTblsGetItemStats(DWORD nIndex)
{
	if (nIndex >= sgtItemStatsDataTblDesc.nSize)
		return NULL;
#line 779
	D2ASSERT(sgtItemStatsDataTblDesc.ptItemStats);
	return &sgtItemStatsDataTblDesc.ptItemStats[nIndex];
}

PTITEMSTXT __stdcall ItemTblsFindItemByCode(DWORD dwCode, int *pnIndex)
{
	int nIndex;

	nIndex = ExcelIndexGetIndexFromCode(sgtDataTables.ptItemsIndex, dwCode, 0);
	if (nIndex < 0)
	{
		*pnIndex = 0;
		return NULL;
	}
	*pnIndex = nIndex;
	return &sgtItemStatsDataTblDesc.ptItemStats[nIndex];
}

int __stdcall ItemTblsFindItemIndexByCode(DWORD dwCode)
{
	return ExcelIndexGetIndexFromCode(sgtDataTables.ptItemsIndex, dwCode, 0);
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
		{ "divide", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, divide), NULL },
		{ "multiply", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, multiply), NULL },
		{ "add", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, add), NULL },
		{ "rare", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, rare), NULL },
		{ "maxlevel", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, maxlevel), NULL },
		{ "levelreq", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, levelreq), NULL },
		{ "classspecific", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, classspecific), &sgtDataTables.ptPlayerClassIndex },
		{ "class", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, Class), &sgtDataTables.ptPlayerClassIndex },
		{ "classlevelreq", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, classlevelreq), NULL },
		{ "mod1code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MAGICAFFIXTXT, mod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "mod2code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MAGICAFFIXTXT, mod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "mod3code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MAGICAFFIXTXT, mod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "itype1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, itype[0]), &sgtDataTables.ptItemTypesIndex },
		{ "itype2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, itype[1]), &sgtDataTables.ptItemTypesIndex },
		{ "itype3", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, itype[2]), &sgtDataTables.ptItemTypesIndex },
		{ "itype4", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, itype[3]), &sgtDataTables.ptItemTypesIndex },
		{ "itype5", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, itype[4]), &sgtDataTables.ptItemTypesIndex },
		{ "itype6", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, itype[5]), &sgtDataTables.ptItemTypesIndex },
		{ "itype7", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, itype[6]), &sgtDataTables.ptItemTypesIndex },
		{ "etype1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, etype[0]), &sgtDataTables.ptItemTypesIndex },
		{ "etype2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, etype[1]), &sgtDataTables.ptItemTypesIndex },
		{ "etype3", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, etype[2]), &sgtDataTables.ptItemTypesIndex },
		{ "etype4", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, etype[3]), &sgtDataTables.ptItemTypesIndex },
		{ "etype5", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, etype[4]), &sgtDataTables.ptItemTypesIndex },
		{ "transformcolor", EXCEL_TYPE_CODETOBYTE, 0, offsetof(MAGICAFFIXTXT, transformcolor), &sgtDataTables.ptColorsIndex },
		{ "frequency", EXCEL_TYPE_BYTE, 0, offsetof(MAGICAFFIXTXT, frequency), NULL },
		{ "mod1param", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[0].param), NULL },
		{ "mod1min", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[0].nModMin), NULL },
		{ "mod1max", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[0].nModMax), NULL },
		{ "mod2param", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[1].param), NULL },
		{ "mod2min", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[1].nModMin), NULL },
		{ "mod2max", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[1].nModMax), NULL },
		{ "mod3param", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[2].param), NULL },
		{ "mod3min", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[2].nModMin), NULL },
		{ "mod3max", EXCEL_TYPE_DWORD, 0, offsetof(MAGICAFFIXTXT, mod[2].nModMax), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	int nSuffixes;
	int nPrefixes;
	int nAutoMagic;
	PTMAGICAFFIXTXT ptSuffixes;
	PTMAGICAFFIXTXT ptPrefixes;
	PTMAGICAFFIXTXT ptAutoMagic;
	void *pString;
	int i;

	ptSuffixes = (PTMAGICAFFIXTXT)DataTblsAllocAndTokenize(hArchive, "magicsuffix", tDesc, &nSuffixes, sizeof(MAGICAFFIXTXT));
	ptPrefixes = (PTMAGICAFFIXTXT)DataTblsAllocAndTokenize(hArchive, "magicprefix", tDesc, &nPrefixes, sizeof(MAGICAFFIXTXT));
	ptAutoMagic = (PTMAGICAFFIXTXT)DataTblsAllocAndTokenize(hArchive, "automagic", tDesc, &nAutoMagic, sizeof(MAGICAFFIXTXT));
	sgtMagicItemModsDataTblDesc.nSize = nAutoMagic + nPrefixes + nSuffixes;
#line 962
	sgtMagicItemModsDataTblDesc.ptItemMods = (PTMAGICAFFIXTXT)D2ALLOCPOOL(NULL, sgtMagicItemModsDataTblDesc.nSize * sizeof(MAGICAFFIXTXT));
	sgtMagicItemModsDataTblDesc.ptSuffixes = sgtMagicItemModsDataTblDesc.ptItemMods;
	memcpy(sgtMagicItemModsDataTblDesc.ptSuffixes, ptSuffixes, nSuffixes * sizeof(MAGICAFFIXTXT));
	sgtMagicItemModsDataTblDesc.ptPrefixes = &sgtMagicItemModsDataTblDesc.ptSuffixes[nSuffixes];
	memcpy(sgtMagicItemModsDataTblDesc.ptPrefixes, ptPrefixes, nPrefixes * sizeof(MAGICAFFIXTXT));
	sgtMagicItemModsDataTblDesc.ptAutoMagic = &sgtMagicItemModsDataTblDesc.ptPrefixes[nPrefixes];
	memcpy(sgtMagicItemModsDataTblDesc.ptAutoMagic, ptAutoMagic, nAutoMagic * sizeof(MAGICAFFIXTXT));
	DataTblsFreeBlock(ptSuffixes);
	DataTblsFreeBlock(ptPrefixes);
	DataTblsFreeBlock(ptAutoMagic);
	pString = NULL;
	for (i = 0; i < sgtMagicItemModsDataTblDesc.nSize; i++)
		sgtMagicItemModsDataTblDesc.ptItemMods[i].wNameString = StrGetStringIdByKey(sgtMagicItemModsDataTblDesc.ptItemMods[i].name, &pString);
}

void __fastcall ItemTblsFreeMagicAffixes(void)
{
	if (sgtMagicItemModsDataTblDesc.ptItemMods)
	{
#line 994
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
#line 1014
		D2ASSERT(sgtMagicItemModsDataTblDesc.ptItemMods);
		ptRow = sgtMagicItemModsDataTblDesc.ptItemMods + nIndex;
#line 1015
		D2ASSERT((sgtMagicItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

void __fastcall ItemTblsLoadRareAffixes(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "name", EXCEL_TYPE_STRING, 31, offsetof(RAREAFFIXTXT, name), NULL },
		{ "version", EXCEL_TYPE_WORD, 0, offsetof(RAREAFFIXTXT, version), NULL },
		{ "itype1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RAREAFFIXTXT, itype[0]), &sgtDataTables.ptItemTypesIndex },
		{ "itype2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RAREAFFIXTXT, itype[1]), &sgtDataTables.ptItemTypesIndex },
		{ "itype3", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RAREAFFIXTXT, itype[2]), &sgtDataTables.ptItemTypesIndex },
		{ "itype4", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RAREAFFIXTXT, itype[3]), &sgtDataTables.ptItemTypesIndex },
		{ "itype5", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RAREAFFIXTXT, itype[4]), &sgtDataTables.ptItemTypesIndex },
		{ "itype6", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RAREAFFIXTXT, itype[5]), &sgtDataTables.ptItemTypesIndex },
		{ "itype7", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RAREAFFIXTXT, itype[6]), &sgtDataTables.ptItemTypesIndex },
		{ "etype1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RAREAFFIXTXT, etype[0]), &sgtDataTables.ptItemTypesIndex },
		{ "etype2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RAREAFFIXTXT, etype[1]), &sgtDataTables.ptItemTypesIndex },
		{ "etype3", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RAREAFFIXTXT, etype[2]), &sgtDataTables.ptItemTypesIndex },
		{ "etype4", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RAREAFFIXTXT, etype[3]), &sgtDataTables.ptItemTypesIndex },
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
#line 1077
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
#line 1100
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
#line 1120
		D2ASSERT(sgtRareItemModsDataTblDesc.ptItemMods);
		ptRow = sgtRareItemModsDataTblDesc.ptItemMods + nIndex;
#line 1121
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
		{ "completed", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUEITEMSTXT, completed), NULL },
		{ "rarity", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, rarity), NULL },
		{ "levelreq", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUEITEMSTXT, levelreq), NULL },
		{ "cost mult", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, cost_mult), NULL },
		{ "cost add", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, cost_add), NULL },
		{ "itemmod1code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "itemmod2code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "itemmod3code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "itemmod4code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "itemmod5code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "itemmod6code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "itemmod7code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[6].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "itemmod8code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[7].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "itemmod9code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[8].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "itemmod10code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[9].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "itemmod1param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[0].param), NULL },
		{ "itemmod1min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[0].nModMin), NULL },
		{ "itemmod1max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[0].nModMax), NULL },
		{ "itemmod2param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[1].param), NULL },
		{ "itemmod2min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[1].nModMin), NULL },
		{ "itemmod2max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[1].nModMax), NULL },
		{ "itemmod3param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[2].param), NULL },
		{ "itemmod3min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[2].nModMin), NULL },
		{ "itemmod3max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[2].nModMax), NULL },
		{ "itemmod4param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[3].param), NULL },
		{ "itemmod4min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[3].nModMin), NULL },
		{ "itemmod4max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[3].nModMax), NULL },
		{ "itemmod5param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[4].param), NULL },
		{ "itemmod5min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[4].nModMin), NULL },
		{ "itemmod5max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[4].nModMax), NULL },
		{ "itemmod6param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[5].param), NULL },
		{ "itemmod6min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[5].nModMin), NULL },
		{ "itemmod6max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[5].nModMax), NULL },
		{ "itemmod7param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[6].param), NULL },
		{ "itemmod7min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[6].nModMin), NULL },
		{ "itemmod7max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[6].nModMax), NULL },
		{ "itemmod8param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[7].param), NULL },
		{ "itemmod8min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[7].nModMin), NULL },
		{ "itemmod8max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[7].nModMax), NULL },
		{ "itemmod9param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[8].param), NULL },
		{ "itemmod9min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[8].nModMin), NULL },
		{ "itemmod9max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[8].nModMax), NULL },
		{ "itemmod10param", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[9].param), NULL },
		{ "itemmod10min", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[9].nModMin), NULL },
		{ "itemmod10max", EXCEL_TYPE_DWORD, 0, offsetof(UNIQUEITEMSTXT, itemmod[9].nModMax), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	PTITEMMODTXT ptMod;
	void *pString;
	int i;

	sgtUniqueItemModsDataTblDesc.ptItemMods = (PTUNIQUEITEMSTXT)DataTblsAllocAndTokenize(hArchive, "uniqueitems", tDesc, &sgtUniqueItemModsDataTblDesc.nSize, sizeof(UNIQUEITEMSTXT));
	pString = NULL;
	for (i = 0; i < sgtUniqueItemModsDataTblDesc.nSize; i++)
	{
		sgtUniqueItemModsDataTblDesc.ptItemMods[i].wNameString = StrGetStringIdByKey(sgtUniqueItemModsDataTblDesc.ptItemMods[i].name, &pString);
		if (sgtUniqueItemModsDataTblDesc.ptItemMods[i].wNameString == 0)
			sgtUniqueItemModsDataTblDesc.ptItemMods[i].wNameString = 5383;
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
#line 1260
		D2ASSERT(sgtUniqueItemModsDataTblDesc.ptItemMods);
		ptRow = sgtUniqueItemModsDataTblDesc.ptItemMods + nIndex;
#line 1261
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
		{ "numitems", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, numitems), NULL },
		{ "level", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, level), NULL },
		{ "transform", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, transform), NULL },
		{ "transformcolor", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, transformcolor), NULL },
		{ "item1", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, items[0].item), NULL },
		{ "item1 suffix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, items[0].itemsuffix), NULL },
		{ "item1 rarity", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[0].rarity), NULL },
		{ "item1 add", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, items[0].add), NULL },
		{ "item1 lvlreq", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, items[0].lvlreq), NULL },
		{ "item1 cost mult", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[0].cost_mult), NULL },
		{ "item1 cost add", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[0].cost_add), NULL },
		{ "item2", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, items[1].item), NULL },
		{ "item2 suffix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, items[1].itemsuffix), NULL },
		{ "item2 rarity", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[1].rarity), NULL },
		{ "item2 add", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, items[1].add), NULL },
		{ "item2 lvlreq", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, items[1].lvlreq), NULL },
		{ "item2 cost mult", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[1].cost_mult), NULL },
		{ "item2 cost add", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[1].cost_add), NULL },
		{ "item3", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, items[2].item), NULL },
		{ "item3 rarity", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[2].rarity), NULL },
		{ "item3 suffix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, items[2].itemsuffix), NULL },
		{ "item3 add", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, items[2].add), NULL },
		{ "item3 lvlreq", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, items[2].lvlreq), NULL },
		{ "item3 cost mult", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[2].cost_mult), NULL },
		{ "item3 cost add", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[2].cost_add), NULL },
		{ "item4", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, items[3].item), NULL },
		{ "item4 suffix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, items[3].itemsuffix), NULL },
		{ "item4 rarity", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[3].rarity), NULL },
		{ "item4 add", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, items[3].add), NULL },
		{ "item4 lvlreq", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, items[3].lvlreq), NULL },
		{ "item4 cost mult", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[3].cost_mult), NULL },
		{ "item4 cost add", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[3].cost_add), NULL },
		{ "item5", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, items[4].item), NULL },
		{ "item5 suffix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, items[4].itemsuffix), NULL },
		{ "item5 rarity", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[4].rarity), NULL },
		{ "item5 add", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, items[4].add), NULL },
		{ "item5 lvlreq", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, items[4].lvlreq), NULL },
		{ "item5 cost mult", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[4].cost_mult), NULL },
		{ "item5 cost add", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[4].cost_add), NULL },
		{ "item6", EXCEL_TYPE_CODE, 0, offsetof(SETITEMSTXT, items[5].item), NULL },
		{ "item6 suffix", EXCEL_TYPE_STRING, 31, offsetof(SETITEMSTXT, items[5].itemsuffix), NULL },
		{ "item6 rarity", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[5].rarity), NULL },
		{ "item6 add", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, items[5].add), NULL },
		{ "item6 lvlreq", EXCEL_TYPE_BYTE, 0, offsetof(SETITEMSTXT, items[5].lvlreq), NULL },
		{ "item6 cost mult", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[5].cost_mult), NULL },
		{ "item6 cost add", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, items[5].cost_add), NULL },
		{ "i1code1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[0][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i1param1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][0].param), NULL },
		{ "i1min1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][0].nModMin), NULL },
		{ "i1max1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][0].nModMax), NULL },
		{ "i1code2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[0][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i1param2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][1].param), NULL },
		{ "i1min2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][1].nModMin), NULL },
		{ "i1max2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][1].nModMax), NULL },
		{ "i1codeA", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[0][2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i1paramA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][2].param), NULL },
		{ "i1minA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][2].nModMin), NULL },
		{ "i1maxA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][2].nModMax), NULL },
		{ "i1codeB", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[0][3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i1paramB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][3].param), NULL },
		{ "i1minB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][3].nModMin), NULL },
		{ "i1maxB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][3].nModMax), NULL },
		{ "i1codeC", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[0][4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i1paramC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][4].param), NULL },
		{ "i1minC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][4].nModMin), NULL },
		{ "i1maxC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][4].nModMax), NULL },
		{ "i1codeD", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[0][5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i1paramD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][5].param), NULL },
		{ "i1minD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][5].nModMin), NULL },
		{ "i1maxD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][5].nModMax), NULL },
		{ "i1codeE", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[0][6].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i1paramE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][6].param), NULL },
		{ "i1minE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][6].nModMin), NULL },
		{ "i1maxE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[0][6].nModMax), NULL },
		{ "i2code1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[1][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i2param1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][0].param), NULL },
		{ "i2min1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][0].nModMin), NULL },
		{ "i2max1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][0].nModMax), NULL },
		{ "i2code2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[1][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i2param2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][1].param), NULL },
		{ "i2min2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][1].nModMin), NULL },
		{ "i2max2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][1].nModMax), NULL },
		{ "i2codeA", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[1][2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i2paramA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][2].param), NULL },
		{ "i2minA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][2].nModMin), NULL },
		{ "i2maxA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][2].nModMax), NULL },
		{ "i2codeB", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[1][3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i2paramB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][3].param), NULL },
		{ "i2minB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][3].nModMin), NULL },
		{ "i2maxB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][3].nModMax), NULL },
		{ "i2codeC", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[1][4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i2paramC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][4].param), NULL },
		{ "i2minC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][4].nModMin), NULL },
		{ "i2maxC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][4].nModMax), NULL },
		{ "i2codeD", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[1][5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i2paramD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][5].param), NULL },
		{ "i2minD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][5].nModMin), NULL },
		{ "i2maxD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][5].nModMax), NULL },
		{ "i2codeE", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[1][6].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i2paramE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][6].param), NULL },
		{ "i2minE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][6].nModMin), NULL },
		{ "i2maxE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[1][6].nModMax), NULL },
		{ "i3code1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[2][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i3param1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][0].param), NULL },
		{ "i3min1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][0].nModMin), NULL },
		{ "i3max1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][0].nModMax), NULL },
		{ "i3code2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[2][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i3param2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][1].param), NULL },
		{ "i3min2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][1].nModMin), NULL },
		{ "i3max2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][1].nModMax), NULL },
		{ "i3codeA", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[2][2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i3paramA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][2].param), NULL },
		{ "i3minA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][2].nModMin), NULL },
		{ "i3maxA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][2].nModMax), NULL },
		{ "i3codeB", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[2][3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i3paramB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][3].param), NULL },
		{ "i3minB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][3].nModMin), NULL },
		{ "i3maxB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][3].nModMax), NULL },
		{ "i3codeC", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[2][4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i3paramC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][4].param), NULL },
		{ "i3minC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][4].nModMin), NULL },
		{ "i3maxC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][4].nModMax), NULL },
		{ "i3codeD", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[2][5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i3paramD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][5].param), NULL },
		{ "i3minD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][5].nModMin), NULL },
		{ "i3maxD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][5].nModMax), NULL },
		{ "i3codeE", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[2][6].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i3paramE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][6].param), NULL },
		{ "i3minE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][6].nModMin), NULL },
		{ "i3maxE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[2][6].nModMax), NULL },
		{ "i4code1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[3][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i4param1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][0].param), NULL },
		{ "i4min1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][0].nModMin), NULL },
		{ "i4max1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][0].nModMax), NULL },
		{ "i4code2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[3][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i4param2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][1].param), NULL },
		{ "i4min2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][1].nModMin), NULL },
		{ "i4max2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][1].nModMax), NULL },
		{ "i4codeA", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[3][2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i4paramA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][2].param), NULL },
		{ "i4minA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][2].nModMin), NULL },
		{ "i4maxA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][2].nModMax), NULL },
		{ "i4codeB", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[3][3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i4paramB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][3].param), NULL },
		{ "i4minB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][3].nModMin), NULL },
		{ "i4maxB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][3].nModMax), NULL },
		{ "i4codeC", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[3][4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i4paramC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][4].param), NULL },
		{ "i4minC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][4].nModMin), NULL },
		{ "i4maxC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][4].nModMax), NULL },
		{ "i4codeD", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[3][5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i4paramD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][5].param), NULL },
		{ "i4minD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][5].nModMin), NULL },
		{ "i4maxD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][5].nModMax), NULL },
		{ "i4codeE", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[3][6].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i4paramE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][6].param), NULL },
		{ "i4minE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][6].nModMin), NULL },
		{ "i4maxE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[3][6].nModMax), NULL },
		{ "i5code1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[4][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i5param1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][0].param), NULL },
		{ "i5min1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][0].nModMin), NULL },
		{ "i5max1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][0].nModMax), NULL },
		{ "i5code2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[4][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i5param2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][1].param), NULL },
		{ "i5min2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][1].nModMin), NULL },
		{ "i5max2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][1].nModMax), NULL },
		{ "i5codeA", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[4][2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i5paramA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][2].param), NULL },
		{ "i5minA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][2].nModMin), NULL },
		{ "i5maxA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][2].nModMax), NULL },
		{ "i5codeB", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[4][3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i5paramB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][3].param), NULL },
		{ "i5minB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][3].nModMin), NULL },
		{ "i5maxB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][3].nModMax), NULL },
		{ "i5codeC", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[4][4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i5paramC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][4].param), NULL },
		{ "i5minC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][4].nModMin), NULL },
		{ "i5maxC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][4].nModMax), NULL },
		{ "i5codeD", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[4][5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i5paramD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][5].param), NULL },
		{ "i5minD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][5].nModMin), NULL },
		{ "i5maxD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][5].nModMax), NULL },
		{ "i5codeE", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[4][6].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i5paramE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][6].param), NULL },
		{ "i5minE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][6].nModMin), NULL },
		{ "i5maxE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[4][6].nModMax), NULL },
		{ "i6code1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[5][0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i6param1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][0].param), NULL },
		{ "i6min1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][0].nModMin), NULL },
		{ "i6max1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][0].nModMax), NULL },
		{ "i6code2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[5][1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i6param2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][1].param), NULL },
		{ "i6min2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][1].nModMin), NULL },
		{ "i6max2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][1].nModMax), NULL },
		{ "i6codeA", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[5][2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i6paramA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][2].param), NULL },
		{ "i6minA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][2].nModMin), NULL },
		{ "i6maxA", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][2].nModMax), NULL },
		{ "i6codeB", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[5][3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i6paramB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][3].param), NULL },
		{ "i6minB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][3].nModMin), NULL },
		{ "i6maxB", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][3].nModMax), NULL },
		{ "i6codeC", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[5][4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i6paramC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][4].param), NULL },
		{ "i6minC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][4].nModMin), NULL },
		{ "i6maxC", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][4].nModMax), NULL },
		{ "i6codeD", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[5][5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i6paramD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][5].param), NULL },
		{ "i6minD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][5].nModMin), NULL },
		{ "i6maxD", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][5].nModMax), NULL },
		{ "i6codeE", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, itemmod[5][6].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "i6paramE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][6].param), NULL },
		{ "i6minE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][6].nModMin), NULL },
		{ "i6maxE", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, itemmod[5][6].nModMax), NULL },
		{ "pcode2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, pmod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "pparam2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, pmod[0].param), NULL },
		{ "pmin2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, pmod[0].nModMin), NULL },
		{ "pmax2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, pmod[0].nModMax), NULL },
		{ "pcode3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, pmod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "pparam3", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, pmod[1].param), NULL },
		{ "pmin3", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, pmod[1].nModMin), NULL },
		{ "pmax3", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, pmod[1].nModMax), NULL },
		{ "pcode4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, pmod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "pparam4", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, pmod[2].param), NULL },
		{ "pmin4", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, pmod[2].nModMin), NULL },
		{ "pmax4", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, pmod[2].nModMax), NULL },
		{ "pcode5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, pmod[3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "pparam5", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, pmod[3].param), NULL },
		{ "pmin5", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, pmod[3].nModMin), NULL },
		{ "pmax5", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, pmod[3].nModMax), NULL },
		{ "fcode1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, fmod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[0].param), NULL },
		{ "fmin1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[0].nModMin), NULL },
		{ "fmax1", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[0].nModMax), NULL },
		{ "fcode2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, fmod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[1].param), NULL },
		{ "fmin2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[1].nModMin), NULL },
		{ "fmax2", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[1].nModMax), NULL },
		{ "fcode3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, fmod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam3", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[2].param), NULL },
		{ "fmin3", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[2].nModMin), NULL },
		{ "fmax3", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[2].nModMax), NULL },
		{ "fcode4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, fmod[3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam4", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[3].param), NULL },
		{ "fmin4", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[3].nModMin), NULL },
		{ "fmax4", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[3].nModMax), NULL },
		{ "fcode5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, fmod[4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam5", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[4].param), NULL },
		{ "fmin5", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[4].nModMin), NULL },
		{ "fmax5", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[4].nModMax), NULL },
		{ "fcode6", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SETITEMSTXT, fmod[5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "fparam6", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[5].param), NULL },
		{ "fmin6", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[5].nModMin), NULL },
		{ "fmax6", EXCEL_TYPE_DWORD, 0, offsetof(SETITEMSTXT, fmod[5].nModMax), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	void *pString;
	int i;
	int j;

	sgtSetItemModsDataTblDesc.ptItemMods = (PTSETITEMSTXT)DataTblsAllocAndTokenize(hArchive, "setitems", tDesc, &sgtSetItemModsDataTblDesc.nSize, sizeof(SETITEMSTXT));
	pString = NULL;
	for (i = 0; i < sgtSetItemModsDataTblDesc.nSize; i++)
	{
		sgtSetItemModsDataTblDesc.ptItemMods[i].wNameString = StrGetStringIdByKey(sgtSetItemModsDataTblDesc.ptItemMods[i].name, &pString);
		for (j = 0; j < 6; j++)
			sgtSetItemModsDataTblDesc.ptItemMods[i].items[j].wItemSuffixString = StrGetStringIdByKey(sgtSetItemModsDataTblDesc.ptItemMods[i].items[j].itemsuffix, &pString);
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

	if (nIndex < sgtSetItemModsDataTblDesc.nSize && nIndex != -1)
	{
#line 1722
		D2ASSERT(sgtSetItemModsDataTblDesc.ptItemMods);
		ptRow = sgtSetItemModsDataTblDesc.ptItemMods + nIndex;
#line 1723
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
		{ "mod1code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(QUALITYITEMSTXT, mod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "mod2code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(QUALITYITEMSTXT, mod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "mod1param", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[0].param), NULL },
		{ "mod1min", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[0].nModMin), NULL },
		{ "mod1max", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[0].nModMax), NULL },
		{ "mod2param", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[1].param), NULL },
		{ "mod2min", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[1].nModMin), NULL },
		{ "mod2max", EXCEL_TYPE_DWORD, 0, offsetof(QUALITYITEMSTXT, mod[1].nModMax), NULL },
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

	void *pString;
	int i;

	sgtHiqualityItemModsDataTblDesc.ptItemMods = (PTQUALITYITEMSTXT)DataTblsAllocAndTokenize(hArchive, "qualityitems", tDesc, &sgtHiqualityItemModsDataTblDesc.nSize, sizeof(QUALITYITEMSTXT));
	pString = NULL;
	for (i = 0; i < sgtHiqualityItemModsDataTblDesc.nSize; i++)
	{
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
#line 1823
		D2ASSERT(sgtHiqualityItemModsDataTblDesc.ptItemMods);
		ptRow = sgtHiqualityItemModsDataTblDesc.ptItemMods + nIndex;
#line 1824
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
		{ "letter", EXCEL_TYPE_STRING, 5, offsetof(GEMSTXT, letter), NULL },
		{ "code", EXCEL_TYPE_CODETODWORD, 0, offsetof(GEMSTXT, code), &sgtDataTables.ptItemsIndex },
		{ "weaponmod1code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, weaponmod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "weaponmod2code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, weaponmod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "weaponmod3code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, weaponmod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "helmmod1code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, helmmod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "helmmod2code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, helmmod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "helmmod3code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, helmmod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "shieldmod1code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, shieldmod[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "shieldmod2code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, shieldmod[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "shieldmod3code", EXCEL_TYPE_NAMETODWORD, 0, offsetof(GEMSTXT, shieldmod[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "transform", EXCEL_TYPE_BYTE, 0, offsetof(GEMSTXT, transform), NULL },
		{ "nummods", EXCEL_TYPE_BYTE, 0, offsetof(GEMSTXT, bNumProperties), NULL },
		{ "weaponmod1param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[0].param), NULL },
		{ "weaponmod1min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[0].nModMin), NULL },
		{ "weaponmod1max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[0].nModMax), NULL },
		{ "weaponmod2param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[1].param), NULL },
		{ "weaponmod2min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[1].nModMin), NULL },
		{ "weaponmod2max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[1].nModMax), NULL },
		{ "weaponmod3param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[2].param), NULL },
		{ "weaponmod3min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[2].nModMin), NULL },
		{ "weaponmod3max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, weaponmod[2].nModMax), NULL },
		{ "helmmod1param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[0].param), NULL },
		{ "helmmod1min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[0].nModMin), NULL },
		{ "helmmod1max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[0].nModMax), NULL },
		{ "helmmod2param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[1].param), NULL },
		{ "helmmod2min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[1].nModMin), NULL },
		{ "helmmod2max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[1].nModMax), NULL },
		{ "helmmod3param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[2].param), NULL },
		{ "helmmod3min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[2].nModMin), NULL },
		{ "helmmod3max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, helmmod[2].nModMax), NULL },
		{ "shieldmod1param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[0].param), NULL },
		{ "shieldmod1min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[0].nModMin), NULL },
		{ "shieldmod1max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[0].nModMax), NULL },
		{ "shieldmod2param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[1].param), NULL },
		{ "shieldmod2min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[1].nModMin), NULL },
		{ "shieldmod2max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[1].nModMax), NULL },
		{ "shieldmod3param", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[2].param), NULL },
		{ "shieldmod3min", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[2].nModMin), NULL },
		{ "shieldmod3max", EXCEL_TYPE_DWORD, 0, offsetof(GEMSTXT, shieldmod[2].nModMax), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	void *pString;
	int i;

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
	}
	for (i = 0; i < sgtItemStatsDataTblDesc.nSize; i++)
		sgtItemStatsDataTblDesc.ptItemStats[i].gemoffset = -1;
	for (i = 0; i < sgtGemItemModsDataTblDesc.nSize; i++)
	{
		if (sgtGemItemModsDataTblDesc.ptItemMods[i].code >= 0)
			sgtItemStatsDataTblDesc.ptItemStats[sgtGemItemModsDataTblDesc.ptItemMods[i].code].gemoffset = i;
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
#line 1985
		D2ASSERT(sgtGemItemModsDataTblDesc.ptItemMods);
		ptRow = sgtGemItemModsDataTblDesc.ptItemMods + nIndex;
#line 1986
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
#line 1995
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
#line 2070
		D2ASSERT(sgtBookItemModsDataTblDesc.ptItemMods);
		ptRow = sgtBookItemModsDataTblDesc.ptItemMods + nIndex;
#line 2071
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
#line 2122
		D2ASSERT(sgtLowQualityItemModsDataTblDesc.ptItemMods);
		ptRow = sgtLowQualityItemModsDataTblDesc.ptItemMods + nIndex;
#line 2123
		D2ASSERT((sgtLowQualityItemModsDataTblDesc.ptItemMods + nIndex));
		return ptRow;
	}
	return NULL;
}

PTITEMRATIOTXT __fastcall ItemTblsLoadItemRatio(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Version", EXCEL_TYPE_WORD, 0, offsetof(ITEMRATIOTXT, Version), NULL },
		{ "Uber", EXCEL_TYPE_BYTE, 0, offsetof(ITEMRATIOTXT, Uber), NULL },
		{ "Class Specific", EXCEL_TYPE_BYTE, 0, offsetof(ITEMRATIOTXT, Class_Specific), NULL },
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

PTITEMRATIOTXT __stdcall ItemTblsGetItemRatio(DWORD dwItemClassIndex, DWORD dwUnused, WORD wVersion)
{
	BOOL bClassSpecific;
	BOOL bUber;
	int nVersion;
	int nFound;
	int i;

	nFound = -1;
	nVersion = -1;
	bClassSpecific = ITEMSIsClassSpecificByIndex(dwItemClassIndex);
	bUber = ITEMSTestUbercodeUnsetNoCheck(dwItemClassIndex);
	for (i = 0; i < sgtItemRatioDataTblDesc.nSize; i++)
	{
		if (bClassSpecific == sgtItemRatioDataTblDesc.ptItemMods[i].Class_Specific && bUber == sgtItemRatioDataTblDesc.ptItemMods[i].Uber && sgtItemRatioDataTblDesc.ptItemMods[i].Version <= wVersion && sgtItemRatioDataTblDesc.ptItemMods[i].Version >= nVersion)
		{
			nVersion = sgtItemRatioDataTblDesc.ptItemMods[i].Version;
			nFound = i;
		}
	}
	if (nFound < 0)
		return NULL;
	return &sgtItemRatioDataTblDesc.ptItemMods[nFound];
}

PTITEMSTATCOSTTXT __fastcall ItemTblsLoadItemStatCost(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "divide", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, divide), NULL },
		{ "multiply", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, multiply), NULL },
		{ "add", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, add), NULL },
		{ "damagerelated", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, damagerelated), NULL },
		{ "itemspecific", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, itemspecific), NULL },
		{ "valshift", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, valshift), NULL },
		{ "save bits", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, save_bits), NULL },
		{ "save add", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, save_add), NULL },
		{ "target stat", EXCEL_TYPE_DWORD, 0, offsetof(ITEMSTATCOSTTXT, target_stat), NULL },
		{ "percent", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, percent), NULL },
		{ "perlevel", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, perlevel), NULL },
		{ "perlevelshift", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, perlevelshift), NULL },
		{ "bytime", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, bytime), NULL },
		{ "encode", EXCEL_TYPE_BYTE, 0, offsetof(ITEMSTATCOSTTXT, encode), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	sgtStatsDataTblDesc.ptStats = (PTITEMSTATCOSTTXT)DataTblsAllocAndTokenize(hArchive, "itemstatcost", tDesc, &sgtStatsDataTblDesc.nSize, sizeof(ITEMSTATCOSTTXT));
	return sgtStatsDataTblDesc.ptStats;
}

void __fastcall ItemTblsFreeItemStatCost(void)
{
	DataTblsFreeBlock(sgtStatsDataTblDesc.ptStats);
}

PTITEMSTATCOSTTXT __stdcall ItemTblsGetItemStatCost(int nStat)
{
#line 2272
	D2ASSERT(nStat >= 0 && nStat < sgtStatsDataTblDesc.nSize);
	return &sgtStatsDataTblDesc.ptStats[nStat];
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
#line 2332
		sgtGambleDataTblDesc.pnItems = (int *)D2ALLOCPOOL(NULL, sgtGambleDataTblDesc.nSize * sizeof(int));
		for (i = 0; i < sgtGambleDataTblDesc.nSize; i++)
		{
			ptItemStats = ItemTblsFindItemByCode(ptGamble[i].code, &nId);
#line 2339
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
#line 2382
		D2FREEPOOL(NULL, sgtGambleDataTblDesc.pnItems);
		sgtGambleDataTblDesc.pnItems = NULL;
		sgtGambleDataTblDesc.nSize = 0;
	}
}

int * __fastcall ItemTblsGetGambleItems(void)
{
	return &sgtGambleDataTblDesc.nSize;
}

void __fastcall ItemTblsLoadItemTypes(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(ITEMTYPESTXT, code), &sgtDataTables.ptItemTypesIndex },
		{ "equiv1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, equiv1), &sgtDataTables.ptItemTypesIndex },
		{ "equiv2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, equiv2), &sgtDataTables.ptItemTypesIndex },
		{ "order", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, order), NULL },
		{ "repair", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, repair), NULL },
		{ "identify", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, identify), NULL },
		{ "mods", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, mods), NULL },
		{ "body", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, body), NULL },
		{ "bodyloc1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, bodyloc1), &sgtDataTables.ptBodyLocsIndex },
		{ "bodyloc2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, bodyloc2), &sgtDataTables.ptBodyLocsIndex },
		{ "shoots", EXCEL_TYPE_CODETODWORD, 0, offsetof(ITEMTYPESTXT, shoots), &sgtDataTables.ptItemTypesIndex },
		{ "quiver", EXCEL_TYPE_CODETODWORD, 0, offsetof(ITEMTYPESTXT, quiver), &sgtDataTables.ptItemTypesIndex },
		{ "throwable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, throwable), NULL },
		{ "reload", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, reload), NULL },
		{ "reequip", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, reequip), NULL },
		{ "autostack", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, autostack), NULL },
		{ "magic", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, magic), NULL },
		{ "rare", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, rare), NULL },
		{ "normal", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, normal), NULL },
		{ "charm", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, charm), NULL },
		{ "gem", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, gem), NULL },
		{ "beltable", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, beltable), NULL },
		{ "maxsock1", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, maxsock1), NULL },
		{ "maxsock25", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, maxsock25), NULL },
		{ "maxsock40", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, maxsock40), NULL },
		{ "treasureclass", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, treasureclass), NULL },
		{ "rarity", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, rarity), NULL },
		{ "staffmods", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, staffmods), &sgtDataTables.ptPlayerClassIndex },
		{ "costformula", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, costformula), NULL },
		{ "class", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, Class), &sgtDataTables.ptPlayerClassIndex },
		{ "storepage", EXCEL_TYPE_CODETOBYTE, 0, offsetof(ITEMTYPESTXT, storepage), &sgtDataTables.ptStorePageIndex },
		{ "varinvgfx", EXCEL_TYPE_BYTE, 0, offsetof(ITEMTYPESTXT, bVarInvGfx), NULL },
		{ "invgfx1", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[0]), NULL },
		{ "invgfx2", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[1]), NULL },
		{ "invgfx3", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[2]), NULL },
		{ "invgfx4", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[3]), NULL },
		{ "invgfx5", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[4]), NULL },
		{ "invgfx6", EXCEL_TYPE_STRING, 31, offsetof(ITEMTYPESTXT, invgfx[5]), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int i;

	sgtDataTables.ptItemTypesIndex = ExcelIndexCreate();
	sgtItemTypeStatsTblDesc.ptItemTypeStats = (PTITEMTYPESTXT)DataTblsAllocAndTokenize(hArchive, "itemtypes", tDesc, &sgtItemTypeStatsTblDesc.nSize, sizeof(ITEMTYPESTXT));
	if (!sgtDataTables.bCompileTables && gbReadBinTables)
	{
		for (i = 0; i < sgtItemTypeStatsTblDesc.nSize; i++)
			ExcelIndexAddCode(sgtDataTables.ptItemTypesIndex, sgtItemTypeStatsTblDesc.ptItemTypeStats[i].code);
	}
}

void __fastcall ItemTblsFreeItemTypes(void)
{
	DataTblsFreeBlock(sgtItemTypeStatsTblDesc.ptItemTypeStats);
	ExcelIndexFree(sgtDataTables.ptItemTypesIndex);
}

ITEMTYPESTATSTBLDESC * __fastcall ItemTblsGetItemTypeDesc(void)
{
	return &sgtItemTypeStatsTblDesc;
}

PTITEMTYPESTXT __stdcall ItemTblsGetItemType(int nIndex)
{
#line 2495
	D2ASSERT(nIndex >= 0 && nIndex < (int)sgtItemTypeStatsTblDesc.nSize);
	return &sgtItemTypeStatsTblDesc.ptItemTypeStats[nIndex];
}

void __fastcall ItemTblsLoadRunes(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "name", EXCEL_TYPE_STRING, 63, offsetof(RUNESTXT, name), NULL },
		{ "rune name", EXCEL_TYPE_STRING, 63, offsetof(RUNESTXT, rune_name), NULL },
		{ "complete", EXCEL_TYPE_BYTE, 0, offsetof(RUNESTXT, complete), NULL },
		{ "server", EXCEL_TYPE_BYTE, 0, offsetof(RUNESTXT, server), NULL },
		{ "itype1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RUNESTXT, itype[0]), &sgtDataTables.ptItemTypesIndex },
		{ "itype2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RUNESTXT, itype[1]), &sgtDataTables.ptItemTypesIndex },
		{ "itype3", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RUNESTXT, itype[2]), &sgtDataTables.ptItemTypesIndex },
		{ "itype4", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RUNESTXT, itype[3]), &sgtDataTables.ptItemTypesIndex },
		{ "itype5", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RUNESTXT, itype[4]), &sgtDataTables.ptItemTypesIndex },
		{ "itype6", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RUNESTXT, itype[5]), &sgtDataTables.ptItemTypesIndex },
		{ "etype1", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RUNESTXT, etype[0]), &sgtDataTables.ptItemTypesIndex },
		{ "etype2", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RUNESTXT, etype[1]), &sgtDataTables.ptItemTypesIndex },
		{ "etype3", EXCEL_TYPE_CODETOBYTE, 0, offsetof(RUNESTXT, etype[2]), &sgtDataTables.ptItemTypesIndex },
		{ "rune1", EXCEL_TYPE_CODETODWORD, 0, offsetof(RUNESTXT, rune[0]), &sgtDataTables.ptItemsIndex },
		{ "rune2", EXCEL_TYPE_CODETODWORD, 0, offsetof(RUNESTXT, rune[1]), &sgtDataTables.ptItemsIndex },
		{ "rune3", EXCEL_TYPE_CODETODWORD, 0, offsetof(RUNESTXT, rune[2]), &sgtDataTables.ptItemsIndex },
		{ "rune4", EXCEL_TYPE_CODETODWORD, 0, offsetof(RUNESTXT, rune[3]), &sgtDataTables.ptItemsIndex },
		{ "rune5", EXCEL_TYPE_CODETODWORD, 0, offsetof(RUNESTXT, rune[4]), &sgtDataTables.ptItemsIndex },
		{ "rune6", EXCEL_TYPE_CODETODWORD, 0, offsetof(RUNESTXT, rune[5]), &sgtDataTables.ptItemsIndex },
		{ "t1code1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[0].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param1", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[0].param), NULL },
		{ "t1min1", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[0].nModMin), NULL },
		{ "t1max1", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[0].nModMax), NULL },
		{ "t1code2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[1].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param2", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[1].param), NULL },
		{ "t1min2", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[1].nModMin), NULL },
		{ "t1max2", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[1].nModMax), NULL },
		{ "t1code3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[2].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param3", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[2].param), NULL },
		{ "t1min3", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[2].nModMin), NULL },
		{ "t1max3", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[2].nModMax), NULL },
		{ "t1code4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[3].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param4", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[3].param), NULL },
		{ "t1min4", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[3].nModMin), NULL },
		{ "t1max4", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[3].nModMax), NULL },
		{ "t1code5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[4].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param5", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[4].param), NULL },
		{ "t1min5", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[4].nModMin), NULL },
		{ "t1max5", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[4].nModMax), NULL },
		{ "t1code6", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[5].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param6", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[5].param), NULL },
		{ "t1min6", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[5].nModMin), NULL },
		{ "t1max6", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[5].nModMax), NULL },
		{ "t1code7", EXCEL_TYPE_NAMETODWORD, 0, offsetof(RUNESTXT, t1[6].nModOffset), &sgtDataTables.ptPropertiesIndex },
		{ "t1param7", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[6].param), NULL },
		{ "t1min7", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[6].nModMin), NULL },
		{ "t1max7", EXCEL_TYPE_DWORD, 0, offsetof(RUNESTXT, t1[6].nModMax), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	char szPath[MAX_PATH];
	HANDLE hFile;

	sgtDataTables.ptRunesIndex = ExcelIndexCreate();
	wsprintfA(szPath, "%s\\%s%s", "DATA\\GLOBAL\\EXCEL", "runessrv", ".txt");
	if (ArchiveOpenFile(hArchive, szPath, &hFile, TRUE))
	{
		ArchiveCloseFile(hArchive, hFile);
#line 2590
		ErrorManagerWarn("Found runessrv.txt in archive - This file should only be in server builds.", D2_THIS_FILE, __LINE__);
	}
	wsprintfA(szPath, "%s\\%s%s", "DATA\\GLOBAL\\EXCEL", "runessrv", ".bin");
	if (ArchiveOpenFile(hArchive, szPath, &hFile, TRUE))
	{
		ArchiveCloseFile(hArchive, hFile);
#line 2594
		ErrorManagerWarn("Found runessrv.bin in archive - This file should only be in server builds.", D2_THIS_FILE, __LINE__);
	}
	wsprintfA(szPath, "%s\\%s%s", "DATA\\GLOBAL\\EXCEL", "runessrv", ".xls");
	if (ArchiveOpenFile(hArchive, szPath, &hFile, TRUE))
	{
		ArchiveCloseFile(hArchive, hFile);
#line 2598
		ErrorManagerWarn("Found runessrv.bin in archive - This file should only be in server builds.", D2_THIS_FILE, __LINE__);
	}
	sgtRuneWordsTblDesc.ptRunes = (PTRUNESTXT)DataTblsAllocAndTokenize(hArchive, "runes", tDesc, &sgtRuneWordsTblDesc.nSize, sizeof(RUNESTXT));
}

RUNEWORDSTBLDESC * __fastcall ItemTblsGetRuneWordDesc(void)
{
	return &sgtRuneWordsTblDesc;
}

void __stdcall ItemTblsSetRuneWord(int nIndex, PTRUNESTXT ptRune)
{
	BYTE *pbTable;
	int nSize;

	if (sgtRuneWordsTblDesc.nSize <= nIndex)
	{
		pbTable = (BYTE *)sgtRuneWordsTblDesc.ptRunes;
		nSize = (nIndex + 1) * sizeof(RUNESTXT);
		if (gbReadBinTables)
		{
			pbTable -= 4;
			nSize += 4;
		}
#line 2653
		pbTable = (BYTE *)ErrorManagerPoolRealloc(NULL, pbTable, nSize, D2_THIS_FILE, __LINE__, 0);
		if (gbReadBinTables)
		{
			*(int *)pbTable = nIndex + 1;
			pbTable += 4;
		}
		sgtRuneWordsTblDesc.ptRunes = (PTRUNESTXT)pbTable;
		memset(&sgtRuneWordsTblDesc.ptRunes[sgtRuneWordsTblDesc.nSize], 0, (nIndex - sgtRuneWordsTblDesc.nSize) * sizeof(RUNESTXT));
		sgtRuneWordsTblDesc.nSize = nIndex + 1;
	}
	sgtRuneWordsTblDesc.ptRunes[nIndex] = *ptRune;
}

PTRUNESTXT __stdcall ItemTblsGetRuneWord(int nIndex)
{
#line 2676
	D2ASSERT(nIndex > 0 && nIndex < (int)sgtRuneWordsTblDesc.nSize);
	return &sgtRuneWordsTblDesc.ptRunes[nIndex];
}
