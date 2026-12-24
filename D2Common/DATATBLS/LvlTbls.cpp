#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\DATATBLS\\LvlTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>

extern LPCRITICAL_SECTION gptSubsFilesCS;
extern "C" DWORD __fastcall FogOrdinal10227(void);

struct AUTOMAPRANGE
{
 	int			nStart;
 	int			nEnd;
};
typedef struct AUTOMAPRANGE AUTOMAPRANGE;
#define NUM_LEVEL_TYPES		36
#define NUM_BASE_TILES		20
typedef AUTOMAPRANGE AUTOMAPRANGES[NUM_LEVEL_TYPES];
static AUTOMAPRANGES sgtAutomapRanges = { 0 };
PTLEVELDATAREC gptLevelDataTxt = NULL;
PTLEVELSREC gptLevelDefsTxt = NULL;
static PTLVLTYPESTXT sgptDrlgLevelTypeDefs = NULL;
int *gpnPortalLevels = NULL;
static int sgnPortalLevels = 0;
int gnLvlTypes = 0;
PTLVLPRESTTXT gptLvlPrestTxt = NULL;
static PTLVLWARPTXT sgptWarpDefs = NULL;
static int sgnWarpDefs = 0;
static PTLVLMAZETXT sgptMazeDefs = NULL;
static int sgnMazeDefs = 0;
static PTLVLSUBTXT sgptTileSubs = NULL;
int gnLvlSub = 0;
static int *sgpnTileSubsTypeStart = NULL;
BYTE *gpbLvlTypeTiles = NULL;
PTPRESETDS1 *gpptPresetFiles = NULL;
static PTPRESETDS1 *sgpptSubsFiles = NULL;
static PTAUTOMAPSUB sgptAutomapSubs = NULL;
static int sgnAutomapSubs = 0;
static D2SEED sgtAutomapSeed;
static D2SEED *sgptAutomapSeed = &sgtAutomapSeed;

static const char sgcszLevelTypeNames[NUM_LEVEL_TYPES][16] =
{
	"None", "1 Town", "1 Wilderness", "1 Cave", "1 Crypt", "1 Monestary", "1 Courtyard", "1 Barracks",
	"1 Jail", "1 Cathedral", "1 Catacombs", "1 Tristram", "2 Town", "2 Sewer", "2 Harem", "2 Basement",
	"2 Desert", "2 Tomb", "2 Lair", "2 Arcane", "3 Town", "3 Jungle", "3 Kurast", "3 Spider", "3 Dungeon",
	"3 Sewer", "4 Town", "4 Mesa", "4 Lava", "5 Town", "5 Siege", "5 Barricade", "5 Temple", "5 Ice", "5 Baal", "5 Lava",
};
static const char sgcszBaseTileNames[NUM_BASE_TILES][8] =
{
	"fl", "wl", "wr", "wtlr", "wtll", "wtr", "wbl", "wbr", "wld", "wrd", "wle", "wre", "co", "sh", "tr", "rf", "ld", "rd", "fd", "fi",
};

#define LEVEL_TYPE_NONE		0

void __fastcall LvlTblsLoadLevels(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Id", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Id), NULL },
		{ "Pal", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Pal), NULL },
		{ "Act", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Act), NULL },
		{ "Rain", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Rain), NULL },
		{ "Mud", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Mud), NULL },
		{ "NoPer", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, NoPer), NULL },
		{ "IsInside", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, IsInside), NULL },
		{ "DrawEdges", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, DrawEdges), NULL },
		{ "WarpDist", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, WarpDist), NULL },
		{ "MonLvl1", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonLvl1), NULL },
		{ "MonLvl2", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonLvl2), NULL },
		{ "MonLvl3", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonLvl3), NULL },
		{ "MonDen", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, MonDen), NULL },
		{ "MonUMin", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonUMin), NULL },
		{ "MonUMax", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonUMax), NULL },
		{ "MonWndr", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonWndr), NULL },
		{ "MonSpcWalk", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, MonSpcWalk), NULL },
		{ "ObjGrp0", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[0]), NULL },
		{ "ObjGrp1", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[1]), NULL },
		{ "ObjGrp2", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[2]), NULL },
		{ "ObjGrp3", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[3]), NULL },
		{ "ObjGrp4", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[4]), NULL },
		{ "ObjGrp5", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[5]), NULL },
		{ "ObjGrp6", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[6]), NULL },
		{ "ObjGrp7", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjGrp[7]), NULL },
		{ "ObjPrb0", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[0]), NULL },
		{ "ObjPrb1", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[1]), NULL },
		{ "ObjPrb2", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[2]), NULL },
		{ "ObjPrb3", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[3]), NULL },
		{ "ObjPrb4", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[4]), NULL },
		{ "ObjPrb5", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[5]), NULL },
		{ "ObjPrb6", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[6]), NULL },
		{ "ObjPrb7", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, ObjPrb[7]), NULL },
		{ "Quest", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Quest), NULL },
		{ "Mtot", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Mtot), NULL },
		{ "M1", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[0]), NULL },
		{ "M2", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[1]), NULL },
		{ "M3", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[2]), NULL },
		{ "M4", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[3]), NULL },
		{ "M5", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[4]), NULL },
		{ "M6", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[5]), NULL },
		{ "M7", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[6]), NULL },
		{ "M8", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[7]), NULL },
		{ "M9", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[8]), NULL },
		{ "M10", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[9]), NULL },
		{ "M11", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[10]), NULL },
		{ "M12", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[11]), NULL },
		{ "M13", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[12]), NULL },
		{ "M14", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[13]), NULL },
		{ "M15", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[14]), NULL },
		{ "M16", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[15]), NULL },
		{ "M17", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[16]), NULL },
		{ "M18", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[17]), NULL },
		{ "M19", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[18]), NULL },
		{ "M20", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[19]), NULL },
		{ "M21", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[20]), NULL },
		{ "M22", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[21]), NULL },
		{ "M23", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[22]), NULL },
		{ "M24", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[23]), NULL },
		{ "M25", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, M[24]), NULL },
		{ "S1", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[0]), NULL },
		{ "S2", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[1]), NULL },
		{ "S3", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[2]), NULL },
		{ "S4", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[3]), NULL },
		{ "S5", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[4]), NULL },
		{ "S6", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[5]), NULL },
		{ "S7", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[6]), NULL },
		{ "S8", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[7]), NULL },
		{ "S9", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[8]), NULL },
		{ "S10", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[9]), NULL },
		{ "S11", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[10]), NULL },
		{ "S12", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[11]), NULL },
		{ "S13", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[12]), NULL },
		{ "S14", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[13]), NULL },
		{ "S15", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[14]), NULL },
		{ "S16", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[15]), NULL },
		{ "S17", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[16]), NULL },
		{ "S18", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[17]), NULL },
		{ "S19", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[18]), NULL },
		{ "S20", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[19]), NULL },
		{ "S21", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[20]), NULL },
		{ "S22", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[21]), NULL },
		{ "S23", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[22]), NULL },
		{ "S24", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[23]), NULL },
		{ "S25", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, S[24]), NULL },
		{ "Utot", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Utot), NULL },
		{ "U1", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[0]), NULL },
		{ "U2", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[1]), NULL },
		{ "U3", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[2]), NULL },
		{ "U4", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[3]), NULL },
		{ "U5", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[4]), NULL },
		{ "U6", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[5]), NULL },
		{ "U7", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[6]), NULL },
		{ "U8", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[7]), NULL },
		{ "U9", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[8]), NULL },
		{ "U10", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[9]), NULL },
		{ "U11", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[10]), NULL },
		{ "U12", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[11]), NULL },
		{ "U13", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[12]), NULL },
		{ "U14", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[13]), NULL },
		{ "U15", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[14]), NULL },
		{ "U16", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[15]), NULL },
		{ "U17", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[16]), NULL },
		{ "U18", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[17]), NULL },
		{ "U19", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[18]), NULL },
		{ "U20", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[19]), NULL },
		{ "U21", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[20]), NULL },
		{ "U22", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[21]), NULL },
		{ "U23", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[22]), NULL },
		{ "U24", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[23]), NULL },
		{ "U25", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, U[24]), NULL },
		{ "C1", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, C[0]), NULL },
		{ "C2", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, C[1]), NULL },
		{ "C3", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, C[2]), NULL },
		{ "C4", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, C[3]), NULL },
		{ "C5", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, C[4]), NULL },
		{ "CA1", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, CA[0]), NULL },
		{ "CA2", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, CA[1]), NULL },
		{ "CA3", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, CA[2]), NULL },
		{ "CA4", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, CA[3]), NULL },
		{ "CA5", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, CA[4]), NULL },
		{ "CD1", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, CD[0]), NULL },
		{ "CD2", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, CD[1]), NULL },
		{ "CD3", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, CD[2]), NULL },
		{ "CD4", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, CD[3]), NULL },
		{ "CD5", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, CD[4]), NULL },
		{ "Themes", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, Themes), NULL },
		{ "FloorFilter", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, FloorFilter), NULL },
		{ "BlankScreen", EXCEL_TYPE_DWORD, 0, offsetof(LEVELDATAREC, BlankScreen), NULL },
		{ "SoundEnv", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, SoundEnv), NULL },
		{ "Waypoint", EXCEL_TYPE_BYTE, 0, offsetof(LEVELDATAREC, Waypoint), NULL },
		{ "LevelName", EXCEL_TYPE_STRING, 39, offsetof(LEVELDATAREC, LevelName), NULL },
		{ "LevelWarp", EXCEL_TYPE_STRING, 39, offsetof(LEVELDATAREC, LevelWarp), NULL },
		{ "EntryFile", EXCEL_TYPE_STRING, 39, offsetof(LEVELDATAREC, EntryFile), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int nSize;
	PTLEVELDATAREC ptLevel;
	int i;
	int j;

	gptLevelDataTxt = (PTLEVELDATAREC)DataTblsAllocAndTokenize(hArchive, "levels", tDesc, &nSize, sizeof(LEVELDATAREC));
#line 190
	D2ASSERT(NUM_LEVEL_IDS == nSize);
	for (i = 0; i < nSize; i++)
	{
		ptLevel = &gptLevelDataTxt[i];
		for (j = 0; j < 20; j++)
			((DWORD *)ptLevel->wszLevelName)[j] = 0;
		for (j = 0; j < 20; j++)
			((DWORD *)ptLevel->wszLevelWarp)[j] = 0;
		(void)D2LangUnicodestrncpy(ptLevel->wszLevelName, StrGetStringByKey(ptLevel->LevelName), 40);
		ptLevel->wszLevelName[39] = 0;
		(void)D2LangUnicodestrncpy(ptLevel->wszLevelWarp, StrGetStringByKey(ptLevel->LevelWarp), 40);
		ptLevel->wszLevelWarp[39] = 0;
	}
	for (i = 109; i <= NUM_LEVEL_IDS - 1; i++)
	{
		ptLevel = &gptLevelDataTxt[i];
		for (j = 0; j < 25; j++)
		{
			ptLevel->M[j] += 436;
			ptLevel->U[j] += 436;
		}
		for (j = 0; j < 5; j++)
		{
			if (ptLevel->C[j])
				ptLevel->C[j] += 436;
		}
	}
}

PTLEVELDATAREC __stdcall LvlTblsGetLevelData(int eLevelID)
{
#line 226
	D2ASSERT(eLevelID < NUM_LEVEL_IDS);
#line 227
	D2ASSERT(eLevelID > 0);
	return &gptLevelDataTxt[eLevelID];
}

BYTE __stdcall LvlTblsGetRain(int eLevelID)
{
	return gptLevelDataTxt[eLevelID].Rain;
}

BYTE __stdcall LvlTblsGetNoPer(int eLevelID)
{
	return gptLevelDataTxt[eLevelID].NoPer;
}

BYTE __stdcall LvlTblsGetMud(int eLevelID)
{
	return gptLevelDataTxt[eLevelID].Mud;
}

void __fastcall LvlTblsFreeLevels(void)
{
	DataTblsFreeBlock(gptLevelDataTxt);
}

int * __fastcall LvlTblsGetPortalLevels(int *pnCount)
{
	*pnCount = sgnPortalLevels;
	return gpnPortalLevels;
}

void __fastcall LvlTblsLoadLevelDefs(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Layer", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Layer), NULL },
		{ "SizeX", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SizeX), NULL },
		{ "SizeY", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SizeY), NULL },
		{ "OffsetX", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, OffsetX), NULL },
		{ "OffsetY", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, OffsetY), NULL },
		{ "Depend", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Depend), NULL },
		{ "DrlgType", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, DrlgType), NULL },
		{ "LevelType", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, LevelType), NULL },
		{ "SubType", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SubType), NULL },
		{ "SubTheme", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SubTheme), NULL },
		{ "SubWaypoint", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SubWaypoint), NULL },
		{ "SubShrine", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SubShrine), NULL },
		{ "Vis0", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[0]), NULL },
		{ "Vis1", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[1]), NULL },
		{ "Vis2", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[2]), NULL },
		{ "Vis3", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[3]), NULL },
		{ "Vis4", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[4]), NULL },
		{ "Vis5", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[5]), NULL },
		{ "Vis6", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[6]), NULL },
		{ "Vis7", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Vis[7]), NULL },
		{ "Warp0", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[0]), NULL },
		{ "Warp1", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[1]), NULL },
		{ "Warp2", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[2]), NULL },
		{ "Warp3", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[3]), NULL },
		{ "Warp4", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[4]), NULL },
		{ "Warp5", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[5]), NULL },
		{ "Warp6", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[6]), NULL },
		{ "Warp7", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Warp[7]), NULL },
		{ "Intensity", EXCEL_TYPE_BYTE, 0, offsetof(LEVELSREC, Intensity), NULL },
		{ "Red", EXCEL_TYPE_BYTE, 0, offsetof(LEVELSREC, Red), NULL },
		{ "Green", EXCEL_TYPE_BYTE, 0, offsetof(LEVELSREC, Green), NULL },
		{ "Blue", EXCEL_TYPE_BYTE, 0, offsetof(LEVELSREC, Blue), NULL },
		{ "Portal", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Portal), NULL },
		{ "Position", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, Position), NULL },
		{ "SaveMonsters", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, SaveMonsters), NULL },
		{ "LOSDraw", EXCEL_TYPE_DWORD, 0, offsetof(LEVELSREC, LOSDraw), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTLEVELSREC ptLevels;
	int nPortalIndex;
	int i;

	ptLevels = (PTLEVELSREC)DataTblsAllocAndTokenize(hArchive, "leveldefs", tDesc, NULL, sizeof(LEVELSREC));
	gptLevelDefsTxt = ptLevels;
	sgnPortalLevels = 0;
	for (i = 0; i < NUM_LEVEL_IDS; i++)
	{
		if (ptLevels[i].Portal)
			sgnPortalLevels++;
	}
	if (sgnPortalLevels)
	{
#line 277
		gpnPortalLevels = (int *)D2ALLOCPOOL(NULL, sgnPortalLevels * sizeof(int));
		memset(gpnPortalLevels, 0, sgnPortalLevels * sizeof(int));
	}
	nPortalIndex = 0;
	for (i = 0; i < NUM_LEVEL_IDS; ptLevels++, i++)
	{
		if (ptLevels->Portal)
		{
#line 287
			D2ASSERT(nPortalIndex < sgnPortalLevels);
			gpnPortalLevels[nPortalIndex++] = i;
		}
	}
}

void __fastcall LvlTblsFreeLevelDefs(void)
{
	DataTblsFreeBlock(gptLevelDefsTxt);
	if (gpnPortalLevels)
	{
#line 372
		D2FREEPOOL(NULL, gpnPortalLevels);
	}
}

PTLEVELSREC __fastcall LvlTblsGetLevelDef(int eLevelID)
{
	return &gptLevelDefsTxt[eLevelID];
}

void __fastcall LvlTblsLoadLvlTypes(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "File 1", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[0]), NULL },
		{ "File 2", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[1]), NULL },
		{ "File 3", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[2]), NULL },
		{ "File 4", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[3]), NULL },
		{ "File 5", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[4]), NULL },
		{ "File 6", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[5]), NULL },
		{ "File 7", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[6]), NULL },
		{ "File 8", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[7]), NULL },
		{ "File 9", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[8]), NULL },
		{ "File 10", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[9]), NULL },
		{ "File 11", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[10]), NULL },
		{ "File 12", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[11]), NULL },
		{ "File 13", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[12]), NULL },
		{ "File 14", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[13]), NULL },
		{ "File 15", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[14]), NULL },
		{ "File 16", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[15]), NULL },
		{ "File 17", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[16]), NULL },
		{ "File 18", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[17]), NULL },
		{ "File 19", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[18]), NULL },
		{ "File 20", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[19]), NULL },
		{ "File 21", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[20]), NULL },
		{ "File 22", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[21]), NULL },
		{ "File 23", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[22]), NULL },
		{ "File 24", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[23]), NULL },
		{ "File 25", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[24]), NULL },
		{ "File 26", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[25]), NULL },
		{ "File 27", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[26]), NULL },
		{ "File 28", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[27]), NULL },
		{ "File 29", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[28]), NULL },
		{ "File 30", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[29]), NULL },
		{ "File 31", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[30]), NULL },
		{ "File 32", EXCEL_TYPE_STRING, 59, offsetof(LVLTYPESTXT, File[31]), NULL },
		{ "Act", EXCEL_TYPE_BYTE, 0, offsetof(LVLTYPESTXT, Act), NULL },
		{ "Expansion", EXCEL_TYPE_DWORD, 0, offsetof(LVLTYPESTXT, Expansion), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	char szPath[60];
	PTLVLTYPESTXT ptLvlTypes;
	char *pszFile;
	int nLength;
	int k;
	int i;
	DWORD j;

	sgptDrlgLevelTypeDefs = (PTLVLTYPESTXT)DataTblsAllocAndTokenize(hArchive, "lvltypes", tDesc, &gnLvlTypes, sizeof(LVLTYPESTXT));
	ptLvlTypes = sgptDrlgLevelTypeDefs;
	for (i = 0; i < gnLvlTypes; ptLvlTypes++, i++)
	{
		for (j = 0; j < 32; j++)
		{
			pszFile = ptLvlTypes->File[j];
			nLength = strlen(pszFile);
			if (nLength != 0)
			{
				for (k = 0; k < nLength; k++)
				{
					if (pszFile[k] == '/')
						pszFile[k] = '\\';
				}
			}
			if (nLength > 1)
			{
				wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\TILES", pszFile);
				strcpy(pszFile, szPath);
			}
		}
	}
}

void __fastcall LvlTblsFreeLvlTypes(void)
{
	DataTblsFreeBlock(sgptDrlgLevelTypeDefs);
}

PTLVLTYPESTXT __stdcall LvlTblsGetLevelTypeDef(int nType)
{
#line 485
	D2ASSERT(sgptDrlgLevelTypeDefs);
	return &sgptDrlgLevelTypeDefs[nType];
}

BOOL __stdcall LvlTblsTestLevelTypeAct(int nType, BYTE bAct)
{
	PTLVLTYPESTXT ptType;

	ptType = LvlTblsGetLevelTypeDef(nType);
	if (ptType && ptType->Act == bAct)
		return TRUE;
	return FALSE;
}

void __stdcall LvlTblsGetLevelTypeFile(int nType, int nFile, char *pszFile)
{
	PTLVLTYPESTXT ptType;

	ptType = LvlTblsGetLevelTypeDef(nType);
	pszFile[0] = '\0';
	if (ptType && nFile < (int)arrsize(ptType->File))
		strcpy(pszFile, ptType->File[nFile]);
}

void __fastcall LvlTblsLoadLvlPrest(HD2ARCHIVE hArchive, BOOL fLoadFiles)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Def", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Def), NULL },
		{ "LevelId", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, LevelId), NULL },
		{ "Populate", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Populate), NULL },
		{ "Logicals", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Logicals), NULL },
		{ "Outdoors", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Outdoors), NULL },
		{ "Animate", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Animate), NULL },
		{ "KillEdge", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, KillEdge), NULL },
		{ "FillBlanks", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, FillBlanks), NULL },
		{ "SizeX", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, SizeX), NULL },
		{ "SizeY", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, SizeY), NULL },
		{ "AutoMap", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, AutoMap), NULL },
		{ "Scan", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Scan), NULL },
		{ "Pops", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Pops), NULL },
		{ "PopPad", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, PopPad), NULL },
		{ "Files", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Files), NULL },
		{ "File1", EXCEL_TYPE_STRING, 59, offsetof(LVLPRESTTXT, File[0]), NULL },
		{ "File2", EXCEL_TYPE_STRING, 59, offsetof(LVLPRESTTXT, File[1]), NULL },
		{ "File3", EXCEL_TYPE_STRING, 59, offsetof(LVLPRESTTXT, File[2]), NULL },
		{ "File4", EXCEL_TYPE_STRING, 59, offsetof(LVLPRESTTXT, File[3]), NULL },
		{ "File5", EXCEL_TYPE_STRING, 59, offsetof(LVLPRESTTXT, File[4]), NULL },
		{ "File6", EXCEL_TYPE_STRING, 59, offsetof(LVLPRESTTXT, File[5]), NULL },
		{ "Dt1Mask", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Dt1Mask), NULL },
		{ "Expansion", EXCEL_TYPE_DWORD, 0, offsetof(LVLPRESTTXT, Expansion), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	char szPath[60];
	int nSize;
	PTLVLPRESTTXT ptRow;
	char *pszFile;
	int nLength;
	int k;
	int i;
	DWORD j;
	BOOL fExpansion;

	gptLvlPrestTxt = (PTLVLPRESTTXT)DataTblsAllocAndTokenize(hArchive, "lvlprest", tDesc, &nSize, sizeof(LVLPRESTTXT));
#line 567
	D2ASSERT(nSize == NUM_PRESET_DEFS);
	if (fLoadFiles)
	{
#line 573
		gpptPresetFiles = (PTPRESETDS1 *)D2ALLOC2(NUM_PRESET_DEFS * 6 * sizeof(PTPRESETDS1));
		memset(gpptPresetFiles, 0, NUM_PRESET_DEFS * 6 * sizeof(PTPRESETDS1));
	}
	ptRow = gptLvlPrestTxt;
	fExpansion = FogIsExpansion();
	for (i = 0; i < nSize; i++, ptRow++)
	{
		if (!fExpansion && ptRow->Expansion)
			continue;
		for (j = 0; j < 6; j++)
		{
			pszFile = ptRow->File[j];
			nLength = strlen(pszFile);
			if (nLength != 0)
				for (k = 0; k < nLength; k++)
				{
					if (pszFile[k] == '/')
						pszFile[k] = '\\';
				}
			if (nLength > 1)
			{
				wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\TILES", pszFile);
				strcpy(pszFile, szPath);
			}
			if (fLoadFiles && strlen(pszFile) > 1)
				PresetLoadFile(&gpptPresetFiles[i * 6 + j], NULL, pszFile);
		}
	}
}

void __fastcall LvlTblsFreeLvlPrest(void)
{
	int i;

	if (gpptPresetFiles)
	{
		for (i = 0; i < NUM_PRESET_DEFS * 6; i++)
		{
			if (gpptPresetFiles[i])
				PresetFreeFile(&gpptPresetFiles[i]);
		}
#line 611
		D2FREE2(gpptPresetFiles);
		gpptPresetFiles = NULL;
	}
	DataTblsFreeBlock(gptLvlPrestTxt);
}

PTLVLPRESTTXT __stdcall LvlTblsGetPrest(int nIndex)
{
	return &gptLvlPrestTxt[nIndex];
}

PTLVLPRESTTXT __fastcall LvlTblsGetPrestByLevel(int nLevelId)
{
	int i;

	for (i = 0; i < NUM_PRESET_DEFS; i++)
	{
		if (gptLvlPrestTxt[i].LevelId == nLevelId)
			return &gptLvlPrestTxt[i];
	}
	return NULL;
}

void __fastcall LvlTblsLoadLvlWarp(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Id", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, Id), NULL },
		{ "SelectX", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, SelectX), NULL },
		{ "SelectY", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, SelectY), NULL },
		{ "SelectDX", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, SelectDX), NULL },
		{ "SelectDY", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, SelectDY), NULL },
		{ "ExitWalkX", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, ExitWalkX), NULL },
		{ "ExitWalkY", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, ExitWalkY), NULL },
		{ "OffsetX", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, OffsetX), NULL },
		{ "OffsetY", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, OffsetY), NULL },
		{ "LitVersion", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, LitVersion), NULL },
		{ "Tiles", EXCEL_TYPE_DWORD, 0, offsetof(LVLWARPTXT, Tiles), NULL },
		{ "Direction", EXCEL_TYPE_STRING, 1, offsetof(LVLWARPTXT, Direction), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int nSize;

	sgptWarpDefs = (PTLVLWARPTXT)DataTblsAllocAndTokenize(hArchive, "lvlwarp", tDesc, &nSize, sizeof(LVLWARPTXT));
	sgnWarpDefs = nSize;
}

void __fastcall LvlTblsFreeLvlWarp(void)
{
	DataTblsFreeBlock(sgptWarpDefs);
}

PTLVLWARPTXT __fastcall LvlTblsGetWarpDef(int nWarp, char cDirection)
{
	PTLVLWARPTXT ptWarp;
	int i;

#line 686
	D2ASSERT(sgptWarpDefs);
	ptWarp = sgptWarpDefs;
	for (i = 0; i < sgnWarpDefs; ptWarp++, i++)
	{
		if (ptWarp->Id == nWarp && (cDirection == 'b' || ptWarp->Direction[0] == 'b' || ptWarp->Direction[0] == cDirection))
			return ptWarp;
	}
#line 701
	ErrorManagerAssert("Error in DRLG related to stairs that connect levels", D2_THIS_FILE, __LINE__);
	exit(-1);
	return NULL;
}

PTLVLMAZETXT __fastcall LvlTblsLoadLvlMaze(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Level", EXCEL_TYPE_DWORD, 0, offsetof(LVLMAZETXT, Level), NULL },
		{ "Rooms", EXCEL_TYPE_DWORD, 0, offsetof(LVLMAZETXT, Rooms), NULL },
		{ "SizeX", EXCEL_TYPE_DWORD, 0, offsetof(LVLMAZETXT, SizeX), NULL },
		{ "SizeY", EXCEL_TYPE_DWORD, 0, offsetof(LVLMAZETXT, SizeY), NULL },
		{ "Merge", EXCEL_TYPE_DWORD, 0, offsetof(LVLMAZETXT, Merge), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};

	sgptMazeDefs = (PTLVLMAZETXT)DataTblsAllocAndTokenize(hArchive, "lvlmaze", tDesc, &sgnMazeDefs, sizeof(LVLMAZETXT));
	return sgptMazeDefs;
}

void __fastcall LvlTblsFreeLvlMaze(void)
{
	DataTblsFreeBlock(sgptMazeDefs);
}

PTLVLMAZETXT __fastcall LvlTblsGetMazeDef(int nLevelId)
{
	int ii;

#line 740
	D2ASSERT(sgptMazeDefs);
	for (ii = 0; ii < sgnMazeDefs; ii++)
	{
		if (sgptMazeDefs[ii].Level == nLevelId)
			return &sgptMazeDefs[ii];
	}
#line 749
	D2ASSERT(ii < sgnMazeDefs);
}

void __fastcall LvlTblsLoadLvlSub(HD2ARCHIVE hArchive, BOOL fLoadFiles, BOOL fLoadFiles2)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "Type", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Type), NULL },
		{ "File", EXCEL_TYPE_STRING, 59, offsetof(LVLSUBTXT, File), NULL },
		{ "CheckAll", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, CheckAll), NULL },
		{ "BordType", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, BordType), NULL },
		{ "GridSize", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, GridSize), NULL },
		{ "Dt1Mask", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Dt1Mask), NULL },
		{ "Prob0", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Prob[0]), NULL },
		{ "Trials0", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Trials[0]), NULL },
		{ "Max0", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Max[0]), NULL },
		{ "Prob1", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Prob[1]), NULL },
		{ "Trials1", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Trials[1]), NULL },
		{ "Max1", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Max[1]), NULL },
		{ "Prob2", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Prob[2]), NULL },
		{ "Trials2", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Trials[2]), NULL },
		{ "Max2", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Max[2]), NULL },
		{ "Prob3", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Prob[3]), NULL },
		{ "Trials3", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Trials[3]), NULL },
		{ "Max3", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Max[3]), NULL },
		{ "Prob4", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Prob[4]), NULL },
		{ "Trials4", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Trials[4]), NULL },
		{ "Max4", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Max[4]), NULL },
		{ "Expansion", EXCEL_TYPE_DWORD, 0, offsetof(LVLSUBTXT, Expansion), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	char szPath[60];
	int nMaxType;
	int nType;
	char *pszFile;
	int nLength;
	int k;
	int i;
	int ii;
	PTLVLSUBTXT ptLvlSub;
	BOOL fExpansion;

	nMaxType = 0;
	sgptTileSubs = (PTLVLSUBTXT)DataTblsAllocAndTokenize(hArchive, "lvlsub", tDesc, &gnLvlSub, sizeof(LVLSUBTXT));
	for (i = 0; i < gnLvlSub; i++)
	{
		if (sgptTileSubs[i].Type > nMaxType)
			nMaxType = sgptTileSubs[i].Type;
	}
	if (nMaxType)
	{
#line 807
		sgpnTileSubsTypeStart = (int *)D2ALLOCPOOL(NULL, (nMaxType + 1) * sizeof(int));
		memset(sgpnTileSubsTypeStart, 0, (nMaxType + 1) * sizeof(int));
		nType = 0;
		for (i = 0; i < gnLvlSub; i++)
		{
			if (sgptTileSubs[i].Type != nType)
			{
				nType = sgptTileSubs[i].Type;
				sgpnTileSubsTypeStart[nType] = i;
			}
		}
	}
	if (!fLoadFiles)
	{
#line 823
		D2ASSERT(gptSubsFilesCS == FALSE);
#line 825
		gptSubsFilesCS = (LPCRITICAL_SECTION)D2ALLOC2(sizeof(CRITICAL_SECTION));
		InitializeCriticalSection(gptSubsFilesCS);
	}
	if (fLoadFiles || fLoadFiles2)
	{
#line 831
		sgpptSubsFiles = (PTPRESETDS1 *)D2ALLOC2(gnLvlSub * sizeof(PTPRESETDS1));
		memset(sgpptSubsFiles, 0, gnLvlSub * sizeof(PTPRESETDS1));
	}
	ptLvlSub = sgptTileSubs;
	fExpansion = FogIsExpansion();
	for (ii = 0; ii < gnLvlSub; ii++, ptLvlSub++)
	{
		pszFile = ptLvlSub->File;
		nLength = strlen(pszFile);
		if (nLength != 0)
			for (k = 0; k < nLength; k++)
			{
				if (pszFile[k] == '/')
					pszFile[k] = '\\';
			}
		if (nLength > 1)
		{
			wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\TILES", pszFile);
			strcpy(pszFile, szPath);
		}
		if ((fExpansion || !ptLvlSub->Expansion) && (fLoadFiles || fLoadFiles2))
		{
			PresetLoadFile(&sgpptSubsFiles[ii], NULL, pszFile);
#line 850
			D2ASSERT(sgpptSubsFiles[ii]->nClusters);
		}
	}
}

void __fastcall LvlTblsFreeLvlSub(void)
{
	int i;

	if (sgpptSubsFiles)
	{
		for (i = 0; i < gnLvlSub; i++)
		{
			if (sgpptSubsFiles[i])
				PresetFreeFile(&sgpptSubsFiles[i]);
		}
#line 866
		D2FREE2(sgpptSubsFiles);
		sgpptSubsFiles = NULL;
	}
	if (sgptTileSubs)
	{
		for (i = 0; i < gnLvlSub; i++)
			TileSubFreeRow(&sgptTileSubs[i]);
		DataTblsFreeBlock(sgptTileSubs);
		sgptTileSubs = NULL;
	}
	if (sgpnTileSubsTypeStart)
	{
#line 882
		D2FREEPOOL(NULL, sgpnTileSubsTypeStart);
		sgpnTileSubsTypeStart = NULL;
	}
	if (gptSubsFilesCS)
	{
		DeleteCriticalSection(gptSubsFilesCS);
#line 889
		D2FREE2(gptSubsFilesCS);
		gptSubsFilesCS = NULL;
	}
}

PTLVLSUBTXT __fastcall LvlTblsGetTileSubs(int nType)
{
#line 899
	D2ASSERT(nType >= 0);
#line 900
	D2ASSERT(sgptTileSubs);
#line 901
	D2ASSERT(sgpnTileSubsTypeStart);
	return &sgptTileSubs[sgpnTileSubsTypeStart[nType]];
}

void __fastcall LvlTblsLoadLvlTypeFiles(HD2ARCHIVE hArchive)
{
	BYTE *pbTiles;
	char *pszFile;
	int i;
	int j;
	int nSize;
	BOOL fExpansion;

#line 930
	D2ASSERT(sgptDrlgLevelTypeDefs);
#line 933
	nSize = gnLvlTypes * 4096; gpbLvlTypeTiles = (BYTE *)D2ALLOCPOOL(NULL, nSize);
	memset(gpbLvlTypeTiles, 0, nSize);
	pbTiles = gpbLvlTypeTiles;
	fExpansion = FogIsExpansion();
	for (i = 0; i < gnLvlTypes; i++)
	{
		for (j = 0; j < 32; j++)
		{
			pszFile = sgptDrlgLevelTypeDefs[i].File[j];
			if (!strcmp(pszFile, "0"))
				break;
			if (fExpansion || !sgptDrlgLevelTypeDefs[i].Expansion)
				D2CMPTileLibraryAddProject(pbTiles, pszFile);
		}
		pbTiles += 4096;
	}
}

void __fastcall LvlTblsFreeLvlTypeFiles(void)
{
	if (gpbLvlTypeTiles)
	{
#line 972
		D2FREEPOOL(NULL, gpbLvlTypeTiles);
	}
}

static __inline int LvlTblsGetLevelType(const char *pszName)
{
	int ii;

	if (pszName[0] == '0')
		return 0;
	for (ii = 0; ii < NUM_LEVEL_TYPES; ii++)
	{
		if (!strcmp(pszName, sgcszLevelTypeNames[ii]))
			return ii;
	}
#line 1079
	D2ASSERT(ii < NUM_LEVEL_TYPES);
	return ii;
}

static __inline int LvlTblsGetBaseTile(const char *pszName)
{
	int ii;

	if (pszName[0] == '0')
		return 0;
	for (ii = 0; ii < NUM_BASE_TILES; ii++)
	{
		if (!strcmp(pszName, sgcszBaseTileNames[ii]))
			return ii;
	}
#line 1122
	D2ASSERT(ii < NUM_BASE_TILES);
	return ii;
}

void __fastcall LvlTblsLoadAutomap(HD2ARCHIVE hArchive)
{
	SeedInit(sgptAutomapSeed);
	SeedSet(sgptAutomapSeed, 0);
	EXCELCOLDESC tDesc[] =
	{
		{ "LevelName", EXCEL_TYPE_STRING, 15, offsetof(AUTOMAPTXT, LevelName), NULL },
		{ "TileName", EXCEL_TYPE_STRING, 7, offsetof(AUTOMAPTXT, TileName), NULL },
		{ "Style", EXCEL_TYPE_BYTE, 0, offsetof(AUTOMAPTXT, Style), NULL },
		{ "StartSequence", EXCEL_TYPE_BYTE, 0, offsetof(AUTOMAPTXT, StartSequence), NULL },
		{ "EndSequence", EXCEL_TYPE_BYTE, 0, offsetof(AUTOMAPTXT, EndSequence), NULL },
		{ "Cel1", EXCEL_TYPE_DWORD, 0, offsetof(AUTOMAPTXT, Cel[0]), NULL },
		{ "Cel2", EXCEL_TYPE_DWORD, 0, offsetof(AUTOMAPTXT, Cel[1]), NULL },
		{ "Cel3", EXCEL_TYPE_DWORD, 0, offsetof(AUTOMAPTXT, Cel[2]), NULL },
		{ "Cel4", EXCEL_TYPE_DWORD, 0, offsetof(AUTOMAPTXT, Cel[3]), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int nSize;
	PTAUTOMAPTXT ptAutomap;
	PTAUTOMAPSUB ptSubs;
	int nType;
	int ii;
	int k;

	ptAutomap = (PTAUTOMAPTXT)DataTblsAllocAndTokenize(hArchive, "automap", tDesc, &nSize, sizeof(AUTOMAPTXT));
#line 1161
	ptSubs = (PTAUTOMAPSUB)D2ALLOCPOOL(NULL, nSize * sizeof(AUTOMAPSUB));
	memset(ptSubs, 0, nSize * sizeof(AUTOMAPSUB));
	for (ii = 0; ii < nSize; ii++)
	{
		ptSubs[ii].nLevelType = LvlTblsGetLevelType(ptAutomap[ii].LevelName);
		ptSubs[ii].nTile = LvlTblsGetBaseTile(ptAutomap[ii].TileName);
		ptSubs[ii].bStyle = ptAutomap[ii].Style;
		ptSubs[ii].bStartSequence = ptAutomap[ii].StartSequence;
		ptSubs[ii].bEndSequence = ptAutomap[ii].EndSequence;
		ptSubs[ii].anCels[0] = ptAutomap[ii].Cel[0];
		ptSubs[ii].anCels[1] = ptAutomap[ii].Cel[1];
		ptSubs[ii].anCels[2] = ptAutomap[ii].Cel[2];
		ptSubs[ii].anCels[3] = ptAutomap[ii].Cel[3];
		ptSubs[ii].nCelNum = 0;
		for (k = 0; k < 4; k++)
		{
			if (ptSubs[ii].anCels[k] == -1)
				break;
			ptSubs[ii].nCelNum++;
		}
#line 1183
		D2ASSERT(ptSubs[ii].nCelNum);
	}
	DataTblsFreeBlock(ptAutomap);
	sgnAutomapSubs = nSize;
	sgptAutomapSubs = ptSubs;
	for (k = 0; k < NUM_LEVEL_TYPES; k++)
	{
		sgtAutomapRanges[k].nStart = -1;
		sgtAutomapRanges[k].nEnd = -1;
	}
	for (ii = 0; ii < nSize; )
	{
		nType = ptSubs[ii].nLevelType;
		sgtAutomapRanges[nType].nStart = ii;
		while (ii + 1 < nSize && nType == ptSubs[ii + 1].nLevelType)
			ii++;
		ii++;
		sgtAutomapRanges[nType].nEnd = ii;
	}
#line 1210
	D2ASSERT(ii <= nSize);
}

int __fastcall LvlTblsGetAutomapCel(int eLevelType, int nTile, int nStyle, int nSequence)
{
	int nStart;
	int nEnd;
	int i;
	PTAUTOMAPSUB ptSub;
	int nCel;

#line 1217
	D2ASSERT(eLevelType != LEVEL_TYPE_NONE);
	nStart = sgtAutomapRanges[eLevelType].nStart;
	nEnd = sgtAutomapRanges[eLevelType].nEnd;
	if (nStart == -1)
		return -1;
#line 1227
	D2ASSERT(nEnd != -1);
	for (i = nStart; i < nEnd; i++)
	{
		ptSub = &sgptAutomapSubs[i];
		if (ptSub->nLevelType == eLevelType && ptSub->nTile == nTile && (ptSub->bStyle == 255 || ptSub->bStyle == nStyle) && (ptSub->bStartSequence == 255 || (ptSub->bStartSequence <= nSequence && ptSub->bEndSequence >= nSequence)))
		{
			if (sgptAutomapSubs[i].nCelNum)
				nCel = SeedRand(sgptAutomapSeed, sgptAutomapSubs[i].nCelNum);
			else
				nCel = 0;
			return sgptAutomapSubs[i].anCels[nCel];
		}
	}
	return -1;
}

void __fastcall LvlTblsFreeAutomap(void)
{
	if (sgptAutomapSubs)
	{
#line 1249
		D2FREEPOOL(NULL, sgptAutomapSubs);
	}
	sgptAutomapSubs = NULL;
}
