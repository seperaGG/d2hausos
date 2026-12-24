#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\DATATBLS\\DataTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>
#include <stdio.h>

DATATABLES sgtDataTables;
BOOL gbReadBinTables = TRUE;

#define MAX_SKILL_RESTRICTED_STATES		3
static const int sgcnRestrictedStates[MAX_SKILL_RESTRICTED_STATES] =
{
	0, 139, 140,
};

void __fastcall DataTblsResolveNames(void *pRecords, int nRows, int nStride, int nKeyOffset, int nNameOffset, int nNameLength)
{
	Unicode wszName[512];
	Unicode wszKey[512];
	Unicode wszOpen[16];
	Unicode wszClose[16];
	Unicode *pwszString;
	char *pszKey;
	Unicode *pwszDest;
	int i;

	Unicode::toUnicode(wszOpen, "<", 16);
	Unicode::toUnicode(wszClose, ">", 16);
	for (i = 0; i < nRows; i++)
	{
		pszKey = (char *)pRecords + nKeyOffset;
		pwszDest = (Unicode *)((BYTE *)pRecords + nNameOffset);
		memset(pwszDest, 0, nNameLength);
		pwszString = (Unicode *)StrGetStringByKey(pszKey);
		if (pwszString == NULL)
		{
			Unicode::strcpy(wszName, wszOpen);
			Unicode::toUnicode(wszKey, pszKey, nNameLength - 1);
			Unicode::strcat(wszName, wszKey);
			Unicode::strcat(wszName, wszClose);
			Unicode::strncpy(pwszDest, wszName, nNameLength);
		}
		else
			Unicode::strncpy(pwszDest, pwszString, nNameLength);
		pRecords = (BYTE *)pRecords + nStride;
	}
}

DWORD __stdcall DataTblsGetExperience(int nClass, int nLevel)
{
	return (DWORD)(&sgtDataTables.ptExperienceTxt[nLevel + 1].Amazon)[nClass];
}

int __stdcall DataTblsGetMaxLevel(int nClass)
{
	return (&sgtDataTables.ptExperienceTxt[0].Amazon)[nClass];
}

int __stdcall DataTblsGetLevelFromExperience(int nClass, DWORD dwExperience)
{
	int nMaxLevel;
	PTEXPERIENCETXT ptRow;
	int nLevel;

	nMaxLevel = (&sgtDataTables.ptExperienceTxt[0].Amazon)[nClass];
	ptRow = &sgtDataTables.ptExperienceTxt[1];
	for (nLevel = 0; dwExperience >= (DWORD)(&ptRow->Amazon)[nClass]; nLevel++)
	{
		if (nLevel == nMaxLevel)
			break;
		ptRow++;
	}
	return nLevel;
}

PTCHARSTATSTXT __fastcall DataTblsGetCharStatsTxt(void)
{
	return sgtDataTables.ptCharStatsTxt;
}

PTCHARSTATSTXT __stdcall DataTblsGetCharStats(int nClass)
{
	return &sgtDataTables.ptCharStatsTxt[nClass];
}

PTSKILLSTXT __stdcall DataTblsGetSkill(int nSkill)
{
	return &sgtDataTables.ptSkillsTxt[nSkill];
}

int __fastcall DataTblsGetSkillCount(void)
{
	return sgtDataTables.nNumSkills;
}

PTANIMDATATBL __fastcall DataTblsGetAnimData(void)
{
	return sgtDataTables.ptAnimData;
}

static __inline int DataTblsGetRestrictedState(int nLoadedValue)
{
#line 560
	D2ASSERT(nLoadedValue < MAX_SKILL_RESTRICTED_STATES);
	return sgcnRestrictedStates[nLoadedValue];
}

static __inline int DataTblsGetMonAnimMode(char *szAnim)
{
	int nMonMode;

	nMonMode = 7;
	if (szAnim[0] == 'a')
	{
		nMonMode = 4;
		if (szAnim[1] == '2')
			nMonMode = 5;
	}
	if (szAnim[0] == 'r')
		nMonMode = 15;
	if (szAnim[0] == 's')
	{
		if (szAnim[1] == 'e')
			nMonMode = 14;
		else if (szAnim[1] == 'k')
		{
			if (szAnim[2] == '1')
				nMonMode = 8;
			if (szAnim[2] == '2')
				nMonMode = 9;
			if (szAnim[2] == '3')
				nMonMode = 10;
			if (szAnim[2] == '4')
				nMonMode = 11;
		}
	}
	return nMonMode;
}

PTDIFFICULTYLEVELSTXT __stdcall DataTblsGetDifficultyLevel(int nDifficultyLevel)
{
#line 815
	D2ASSERT(nDifficultyLevel < sgtDataTables.nNumDifficultyLevels && nDifficultyLevel >= 0);
	return &sgtDataTables.ptDifficultyLevelsTxt[nDifficultyLevel];
}

void __stdcall DataTblsNothing(DWORD dwUnused1, DWORD dwUnused2, DWORD dwUnused3, DWORD dwUnused4)
{
}

void __stdcall DataTblsWriteBinFile(const char *pszName, void *pRecords, int nSize, int nRows)
{
	char szPath[MAX_PATH];
	FILE *ptFile;

	wsprintfA(szPath, "%s\\%s", "DATA\\GLOBAL\\EXCEL", pszName);
	ptFile = fopen(szPath, "wb");
	if (ptFile)
	{
		fwrite(&nRows, sizeof(nRows), 1, ptFile);
		fwrite(pRecords, nSize, 1, ptFile);
		fclose(ptFile);
	}
}

void * __stdcall DataTblsLoadExcelFile(HD2ARCHIVE hArchive, const char *pszName, const char *pszExt, int *pnSize)
{
	char szPath[MAX_PATH];

	wsprintfA(szPath, "%s\\%s%s", "DATA\\GLOBAL\\EXCEL", pszName, pszExt);
#line 841
	return ArchiveAllocBufferAndRead(hArchive, szPath, (DWORD *)pnSize, D2_THIS_FILE, __LINE__);
}

void * __stdcall DataTblsAllocAndTokenize(HD2ARCHIVE hArchive, char *pszName, void *pDescriptors, int *pnRows, int nStride)
{
	int nSize = 0;
	BYTE *pbData;
	void *hExcel;
	int nRows;
	int nByteSize;
	void *pRecords;
	char szBinName[256];

	if (sgtDataTables.bCompileTables)
	{
		if (_stricmp(pszName, "leveldefs") == 0)
			pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, "levels", ".txt", &nSize);
		else
			pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, pszName, ".txt", &nSize);
#line 994
		D2ASSERT(pbData);
		hExcel = ExcelOpen(pbData, nSize);
		nRows = (int)ExcelGetRowCount(hExcel);
		nByteSize = nRows * nStride;
#line 1001
		pRecords = D2ALLOCPOOL(NULL, nByteSize);
		memset(pRecords, 0, nByteSize);
		ExcelReadRecords(hExcel, pDescriptors, pRecords, nRows, nStride);
		ExcelClose(hExcel);
		strcpy(szBinName, pszName);
		strcat(szBinName, ".bin");
		DataTblsWriteBinFile(szBinName, pRecords, nByteSize, nRows);
#line 1014
		D2FREEPOOL(NULL, pRecords);
	}
	if (gbReadBinTables)
		pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, pszName, ".bin", &nSize);
	else if (_stricmp(pszName, "leveldefs") == 0)
		pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, "levels", ".txt", &nSize);
	else
		pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, pszName, ".txt", &nSize);
#line 1031
	D2ASSERT(pbData);
	if (gbReadBinTables)
	{
		nRows = *(int *)pbData;
		pRecords = pbData + 4;
	}
	else
	{
		hExcel = ExcelOpen(pbData, nSize);
		nRows = (int)ExcelGetRowCount(hExcel);
		nByteSize = nRows * nStride;
#line 1060
		pRecords = D2ALLOCPOOL(NULL, nByteSize);
		memset(pRecords, 0, nByteSize);
		ExcelReadRecords(hExcel, pDescriptors, pRecords, nRows, nStride);
		ExcelClose(hExcel);
	}
	if (pnRows)
		*pnRows = nRows;
	return pRecords;
}

void __stdcall DataTblsSetReady(BOOL bReady)
{
	sgtDataTables.bCompileTables = !bReady;
}

void __stdcall DataTblsFreeBlock(void *pbBuffer)
{
	BYTE *pbData;

	if (pbBuffer)
	{
		if (gbReadBinTables)
		{
			pbData = (BYTE *)pbBuffer - 4;
#line 1095
			D2FREEPOOL(NULL, pbData);
		}
		else
#line 1097
			D2FREEPOOL(NULL, pbBuffer);
	}
}

void __fastcall DataTblsLoadCodeTables(HD2ARCHIVE hArchive);
void __fastcall DataTblsLoadCharStats(HD2ARCHIVE hArchive);
void __fastcall DataTblsLoadSkills(HD2ARCHIVE hArchive);

static void __fastcall DataTblsFreeCodeTables(void)
{
	DataTblsFreeBlock(sgtDataTables.ptPlayerClassTxt);
	ExcelIndexFree(sgtDataTables.ptPlayerClassIndex);
	DataTblsFreeBlock(sgtDataTables.ptBodyLocsTxt);
	ExcelIndexFree(sgtDataTables.ptBodyLocsIndex);
	DataTblsFreeBlock(sgtDataTables.ptStorePageTxt);
	ExcelIndexFree(sgtDataTables.ptStorePageIndex);
	DataTblsFreeBlock(sgtDataTables.ptElemTypesTxt);
	ExcelIndexFree(sgtDataTables.ptElemTypesIndex);
	DataTblsFreeBlock(sgtDataTables.ptHitClassTxt);
	ExcelIndexFree(sgtDataTables.ptHitClassIndex);
	DataTblsFreeBlock(sgtDataTables.ptPropertiesTxt);
	ExcelIndexFree(sgtDataTables.ptPropertiesIndex);
	DataTblsFreeBlock(sgtDataTables.ptCubeModTxt);
	ExcelIndexFree(sgtDataTables.ptCubeModIndex);
	DataTblsFreeBlock(sgtDataTables.ptColorsTxt);
	ExcelIndexFree(sgtDataTables.ptColorsIndex);
	DataTblsFreeBlock(sgtDataTables.ptHireDescTxt);
	ExcelIndexFree(sgtDataTables.ptHireDescIndex);
	DataTblsFreeBlock(sgtDataTables.ptStatesTxt);
	ExcelIndexFree(sgtDataTables.ptStatesIndex);
}

void __stdcall DataTblsFreeAll(void)
{
	DataTblsFreeCodeTables();
	DataTblsFreeBlock(sgtDataTables.ptCharStatsTxt);
	MissileTblsFree();
	OverlayTblsFree();
	DataTblsFreeBlock(sgtDataTables.ptSkillsTxt);
	ExcelIndexFree(sgtDataTables.ptSkillsIndex);
	ItemTblsFreeItemStatCost();
	ItemTblsFreeItems();
	ItemTblsFreeMagicAffixes();
	ItemTblsFreeRareAffixes();
	ItemTblsFreeUniqueItems();
	ItemTblsFreeSetItems();
	ItemTblsFreeQualityItems();
	ItemTblsFreeLowQualityItems();
	ItemTblsFreeGems();
	ItemTblsFreeBooks();
	ItemTblsFreeItemRatio();
	ItemTblsFreeGamble();
	ItemTblsFreeItemTypes();
	TokTblsFree();
	DataTblsFreeBlock(sgtDataTables.ptExperienceTxt);
	AnimTblsFree(sgtDataTables.ptAnimData);
	MonsterTblsFreeMonStats();
	LvlTblsFreeLevels();
	LvlTblsFreeLevelDefs();
	LvlTblsFreeLvlTypes();
	LvlTblsFreeLvlPrest();
	LvlTblsFreeLvlWarp();
	LvlTblsFreeLvlMaze();
	LvlTblsFreeLvlTypeFiles();
	LvlTblsFreeLvlSub();
	LvlTblsFreeAutomap();
	ObjTblsFreeObjects();
	ObjTblsFreeObjGroup();
	ObjTblsFreeShrines();
	InvTblsFree();
	FieldTblsFree();
	BeltTblsFree();
	MonsterTblsFreeTreasureClass();
	MonsterTblsFreeMonItemPercent();
	ArenaFreeArena();
	HoradricCubeFree();
	ArenaFreeCharTemplate();
	TokTblsFreeNothing();
	DataTblsFreeBlock(sgtDataTables.ptDifficultyLevelsTxt);
	MonsterTblsFreeHirelings();
	MonsterTblsFreeNpcs();
}

void __stdcall DataTblsLoadAll(HD2ARCHIVE hArchive, DWORD dwLoadFiles, DWORD dwLoadSubFiles)
{
	DataTblsLoadCodeTables(hArchive);
	ItemTblsLoadItemTypes(hArchive);
	ItemTblsLoadItemStatCost(hArchive);
	DataTblsLoadCharStats(hArchive);
	DataTblsLoadSkills(hArchive);
	MissileTblsLoad(hArchive);
	OverlayTblsLoad(hArchive);
	ArenaLoadArena(hArchive);
	ArenaLoadCharTemplate(hArchive);
	ItemTblsLoadItems(hArchive);
	ItemTblsLoadMagicAffixes(hArchive);
	ItemTblsLoadRareAffixes(hArchive);
	ItemTblsLoadUniqueItems(hArchive);
	ItemTblsLoadSetItems(hArchive);
	ItemTblsLoadGems(hArchive);
	ItemTblsLoadBooks(hArchive);
	ItemTblsLoadQualityItems(hArchive);
	ItemTblsLoadLowQualityItems(hArchive);
	ItemTblsLoadRunes(hArchive);
	ItemTblsLoadItemRatio(hArchive);
	ItemTblsLoadGamble(hArchive);
	TokTblsLoadPlrTypeModes(hArchive);
	TokTblsLoadMonTypeModes(hArchive);
	TokTblsLoadObjTypeModes(hArchive);
	TokTblsLoadComposit(hArchive);
	TokTblsLoadArmType(hArchive);
	{
		EXCELCOLDESC tDesc[] =
		{
			{ "Amazon", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Amazon), NULL },
			{ "Sorceress", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Sorceress), NULL },
			{ "Necromancer", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Necromancer), NULL },
			{ "Paladin", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Paladin), NULL },
			{ "Barbarian", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Barbarian), NULL },
			{ "Druid", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Druid), NULL },
			{ "Assassin", EXCEL_TYPE_DWORD, 0, offsetof(EXPERIENCETXT, Assassin), NULL },
			{ "end", EXCEL_TYPE_END, 0, 0, NULL },
		};

		sgtDataTables.ptExperienceTxt = (PTEXPERIENCETXT)DataTblsAllocAndTokenize(hArchive, "experience", tDesc, NULL, sizeof(EXPERIENCETXT));
	}
	sgtDataTables.ptAnimData = AnimTblsLoad(hArchive);
	LvlTblsLoadLevels(hArchive);
	LvlTblsLoadLevelDefs(hArchive);
	LvlTblsLoadLvlTypes(hArchive);
	if (dwLoadFiles)
		LvlTblsLoadLvlTypeFiles(hArchive);
	LvlTblsLoadLvlPrest(hArchive, dwLoadFiles);
	LvlTblsLoadLvlWarp(hArchive);
	LvlTblsLoadLvlMaze(hArchive);
	LvlTblsLoadLvlSub(hArchive, dwLoadFiles, dwLoadSubFiles);
	LvlTblsLoadAutomap(hArchive);
	ObjTblsLoadObjects(hArchive);
	ObjTblsLoadObjGroup(hArchive);
	ObjTblsLoadShrines(hArchive);
	InvTblsLoad(hArchive);
	FieldTblsLoadFile(hArchive);
	BeltTblsLoad(hArchive);
	MonsterTblsLoadUniqueNames(hArchive, "uniquetitle", 0);
	MonsterTblsLoadUniqueNames(hArchive, "uniqueprefix", 1);
	MonsterTblsLoadUniqueNames(hArchive, "uniquesuffix", 2);
	MonsterTblsLoadUniqueNames(hArchive, "uniqueappellation", 3);
	MonsterTblsLoadTreasureClass(hArchive);
	MonsterTblsLoadMonStats(hArchive);
	MonsterTblsLoadMonItemPercent(hArchive);
	MonsterTblsLoadSuperUniques(hArchive);
	TokTblsLoadNothing(hArchive);
	HoradricCubeLoad(hArchive);
	{
		EXCELCOLDESC tDesc[] =
		{
			{ "ResistPenalty", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, ResistPenalty), NULL },
			{ "DeathExpPenalty", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, DeathExpPenalty), NULL },
			{ "UberCodeOddsNormal", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, UberCodeOddsNormal), NULL },
			{ "UberCodeOddsGood", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, UberCodeOddsGood), NULL },
			{ "UltraCodeOddsNormal", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, UltraCodeOddsNormal), NULL },
			{ "UltraCodeOddsGood", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, UltraCodeOddsGood), NULL },
			{ "LifeStealDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, LifeStealDivisor), NULL },
			{ "ManaStealDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, ManaStealDivisor), NULL },
			{ "MonsterSkillBonus", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, MonsterSkillBonus), NULL },
			{ "MonsterFreezeDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, MonsterFreezeDivisor), NULL },
			{ "MonsterColdDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, MonsterColdDivisor), NULL },
			{ "AiCurseDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, AiCurseDivisor), NULL },
			{ "ExtraUniqueMonsters", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, ExtraUniqueMonsters), NULL },
			{ "UniqueDamageBonus", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, UniqueDamageBonus), NULL },
			{ "ChampionDamageBonus", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, ChampionDamageBonus), NULL },
			{ "HireableBossDamagePercent", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, HireableBossDamagePercent), NULL },
			{ "StaticFieldMin", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, StaticFieldMin), NULL },
			{ "end", EXCEL_TYPE_END, 0, 0, NULL },
		};

		sgtDataTables.ptDifficultyLevelsTxt = (PTDIFFICULTYLEVELSTXT)DataTblsAllocAndTokenize(hArchive, "difficultylevels", tDesc, &sgtDataTables.nNumDifficultyLevels, sizeof(DIFFICULTYLEVELSTXT));
#line 807
		D2ASSERT(sgtDataTables.nNumDifficultyLevels == NUM_DIFFICULTY_LEVELS);
	}
	MonsterTblsLoadHirelings(hArchive);
	MonsterTblsLoadNpcs(hArchive);
}

void __fastcall DataTblsLoadCodeTables(HD2ARCHIVE hArchive)
{
	int nRows;

	EXCELCOLDESC tPlayerClassDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(CODETXT, code), &sgtDataTables.ptPlayerClassIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgtDataTables.ptPlayerClassIndex = ExcelIndexCreate();
	sgtDataTables.ptPlayerClassTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "playerclass", tPlayerClassDesc, &nRows, sizeof(CODETXT));

	EXCELCOLDESC tBodyLocsDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(CODETXT, code), &sgtDataTables.ptBodyLocsIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgtDataTables.ptBodyLocsIndex = ExcelIndexCreate();
	sgtDataTables.ptBodyLocsTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "bodylocs", tBodyLocsDesc, &nRows, sizeof(CODETXT));

	EXCELCOLDESC tStorePageDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(CODETXT, code), &sgtDataTables.ptStorePageIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgtDataTables.ptStorePageIndex = ExcelIndexCreate();
	sgtDataTables.ptStorePageTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "storepage", tStorePageDesc, &nRows, sizeof(CODETXT));

	EXCELCOLDESC tElemTypesDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(CODETXT, code), &sgtDataTables.ptElemTypesIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgtDataTables.ptElemTypesIndex = ExcelIndexCreate();
	sgtDataTables.ptElemTypesTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "elemtypes", tElemTypesDesc, &nRows, sizeof(CODETXT));

	EXCELCOLDESC tHitClassDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(CODETXT, code), &sgtDataTables.ptHitClassIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgtDataTables.ptHitClassIndex = ExcelIndexCreate();
	sgtDataTables.ptHitClassTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "hitclass", tHitClassDesc, &nRows, sizeof(CODETXT));

	EXCELCOLDESC tPropertiesDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDNAME, 0, offsetof(NAMETXT, name), &sgtDataTables.ptPropertiesIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgtDataTables.ptPropertiesIndex = ExcelIndexCreate();
	sgtDataTables.ptPropertiesTxt = (PTNAMETXT)DataTblsAllocAndTokenize(hArchive, "properties", tPropertiesDesc, &nRows, sizeof(NAMETXT));

	EXCELCOLDESC tCubeTypeDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(CODETXT, code), &sgtDataTables.ptCubeTypeIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgtDataTables.ptCubeTypeIndex = ExcelIndexCreate();
	sgtDataTables.ptCubeTypeTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "cubetype", tCubeTypeDesc, &nRows, sizeof(CODETXT));

	EXCELCOLDESC tCubeModDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(CODETXT, code), &sgtDataTables.ptCubeModIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgtDataTables.ptCubeModIndex = ExcelIndexCreate();
	sgtDataTables.ptCubeModTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "cubemod", tCubeModDesc, &nRows, sizeof(CODETXT));

	EXCELCOLDESC tColorsDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(CODETXT, code), &sgtDataTables.ptColorsIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgtDataTables.ptColorsIndex = ExcelIndexCreate();
	sgtDataTables.ptColorsTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "colors", tColorsDesc, &nRows, sizeof(CODETXT));

	EXCELCOLDESC tHireDescDesc[] =
	{
		{ "code", EXCEL_TYPE_ADDCODE, 0, offsetof(CODETXT, code), &sgtDataTables.ptHireDescIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgtDataTables.ptHireDescIndex = ExcelIndexCreate();
	sgtDataTables.ptHireDescTxt = (PTCODETXT)DataTblsAllocAndTokenize(hArchive, "hiredesc", tHireDescDesc, &nRows, sizeof(CODETXT));

	EXCELCOLDESC tStatesDesc[] =
	{
		{ "state", EXCEL_TYPE_ADDNAME, 0, offsetof(NAMETXT, name), &sgtDataTables.ptStatesIndex },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	sgtDataTables.ptStatesIndex = ExcelIndexCreate();
	sgtDataTables.ptStatesTxt = (PTNAMETXT)DataTblsAllocAndTokenize(hArchive, "states", tStatesDesc, &nRows, sizeof(NAMETXT));
}

void __fastcall DataTblsLoadCharStats(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tCharStatsDesc[] =
	{
		{ "class", EXCEL_TYPE_STRING, 15, offsetof(CHARSTATSTXT, Class), NULL },
		{ "str", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, str), NULL },
		{ "dex", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, dex), NULL },
		{ "vit", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, vit), NULL },
		{ "int", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, Int), NULL },
		{ "stamina", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, stamina), NULL },
		{ "hpadd", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, hpadd), NULL },
		{ "PercentStr", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, PercentStr), NULL },
		{ "PercentDex", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, PercentDex), NULL },
		{ "PercentVit", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, PercentVit), NULL },
		{ "PercentInt", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, PercentInt), NULL },
		{ "ManaRegen", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, ManaRegen), NULL },
		{ "ToHitFactor", EXCEL_TYPE_DWORD, 0, offsetof(CHARSTATSTXT, ToHitFactor), NULL },
		{ "WalkVelocity", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, WalkVelocity), NULL },
		{ "RunVelocity", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, RunVelocity), NULL },
		{ "RunDrain", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, RunDrain), NULL },
		{ "LifePerLevel", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, LifePerLevel), NULL },
		{ "StaminaPerLevel", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, StaminaPerLevel), NULL },
		{ "ManaPerLevel", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, ManaPerLevel), NULL },
		{ "LifePerVitality", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, LifePerVitality), NULL },
		{ "StaminaPerVitality", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, StaminaPerVitality), NULL },
		{ "ManaPerMagic", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, ManaPerMagic), NULL },
		{ "BlockFactor", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, BlockFactor), NULL },
		{ "StartSkill", EXCEL_TYPE_DWORD, 0, offsetof(CHARSTATSTXT, StartSkill), NULL },
		{ "basewclass", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, basewclass), NULL },
		{ "item1loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item1loc), &sgtDataTables.ptBodyLocsIndex },
		{ "item2loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item2loc), &sgtDataTables.ptBodyLocsIndex },
		{ "item3loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item3loc), &sgtDataTables.ptBodyLocsIndex },
		{ "item4loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item4loc), &sgtDataTables.ptBodyLocsIndex },
		{ "item5loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item5loc), &sgtDataTables.ptBodyLocsIndex },
		{ "item6loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item6loc), &sgtDataTables.ptBodyLocsIndex },
		{ "item7loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item7loc), &sgtDataTables.ptBodyLocsIndex },
		{ "item8loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item8loc), &sgtDataTables.ptBodyLocsIndex },
		{ "item9loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item9loc), &sgtDataTables.ptBodyLocsIndex },
		{ "item10loc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(CHARSTATSTXT, item10loc), &sgtDataTables.ptBodyLocsIndex },
		{ "item1", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item1), NULL },
		{ "item1count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item1count), NULL },
		{ "item2", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item2), NULL },
		{ "item2count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item2count), NULL },
		{ "item3", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item3), NULL },
		{ "item3count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item3count), NULL },
		{ "item4", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item4), NULL },
		{ "item4count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item4count), NULL },
		{ "item5", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item5), NULL },
		{ "item5count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item5count), NULL },
		{ "item6", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item6), NULL },
		{ "item6count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item6count), NULL },
		{ "item7", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item7), NULL },
		{ "item7count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item7count), NULL },
		{ "item8", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item8), NULL },
		{ "item8count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item8count), NULL },
		{ "item9", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item9), NULL },
		{ "item9count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item9count), NULL },
		{ "item10", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item10), NULL },
		{ "item10count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item10count), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int nRows;

	sgtDataTables.ptCharStatsTxt = (PTCHARSTATSTXT)DataTblsAllocAndTokenize(hArchive, "charstats", tCharStatsDesc, &nRows, sizeof(CHARSTATSTXT));
	DataTblsResolveNames(sgtDataTables.ptCharStatsTxt, nRows, sizeof(CHARSTATSTXT), offsetof(CHARSTATSTXT, Class), offsetof(CHARSTATSTXT, wszClassName), 16);
}

void __fastcall DataTblsLoadSkills(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "skill", EXCEL_TYPE_ADDNAME, 0, offsetof(SKILLSTXT, skill), &sgtDataTables.ptSkillsIndex },
		{ "charclass", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SKILLSTXT, charclass), &sgtDataTables.ptPlayerClassIndex },
		{ "monster", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, monster), NULL },
		{ "enhanceable", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, enhanceable), NULL },
		{ "itemeffect", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, itemeffect), NULL },
		{ "reqskill1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SKILLSTXT, reqskill1), &sgtDataTables.ptSkillsIndex },
		{ "reqskill2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SKILLSTXT, reqskill2), &sgtDataTables.ptSkillsIndex },
		{ "reqskill3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SKILLSTXT, reqskill3), &sgtDataTables.ptSkillsIndex },
		{ "EType", EXCEL_TYPE_CODETOBYTE, 0, offsetof(SKILLSTXT, EType), &sgtDataTables.ptElemTypesIndex },
		{ "isaura", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, isaura), NULL },
		{ "cost mult", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, cost_mult), NULL },
		{ "cost add", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, cost_add), NULL },
		{ "caster state", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SKILLSTXT, caster_state), &sgtDataTables.ptStatesIndex },
		{ "victim state", EXCEL_TYPE_NAMETODWORD, 0, offsetof(SKILLSTXT, victim_state), &sgtDataTables.ptStatesIndex },
		{ "ClassReq", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ClassReq), NULL },
		{ "AttackRank", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, AttackRank), NULL },
		{ "itemclass1", EXCEL_TYPE_CODE, 0, offsetof(SKILLSTXT, itemclass[0]), NULL },
		{ "itemclass2", EXCEL_TYPE_CODE, 0, offsetof(SKILLSTXT, itemclass[1]), NULL },
		{ "itemclass3", EXCEL_TYPE_CODE, 0, offsetof(SKILLSTXT, itemclass[2]), NULL },
		{ "itemclass4", EXCEL_TYPE_CODE, 0, offsetof(SKILLSTXT, itemclass[3]), NULL },
		{ "itemclass5", EXCEL_TYPE_CODE, 0, offsetof(SKILLSTXT, itemclass[4]), NULL },
		{ "itemclass6", EXCEL_TYPE_CODE, 0, offsetof(SKILLSTXT, itemclass[5]), NULL },
		{ "anim", EXCEL_TYPE_STRING, 7, offsetof(SKILLSTXT, anim), NULL },
		{ "monanim", EXCEL_TYPE_STRING, 7, offsetof(SKILLSTXT, monanim), NULL },
		{ "seqnum", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, seqnum), NULL },
		{ "Durability", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, Durability), NULL },
		{ "Shiver", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, Shiver), NULL },
		{ "UseAttackRate", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, UseAttackRate), NULL },
		{ "LineOfSight", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, LineOfSight), NULL },
		{ "TargetableOnly", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, TargetableOnly), NULL },
		{ "SearchEnemyXY", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, SearchEnemyXY), NULL },
		{ "SearchMonsterNear", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, SearchMonsterNear), NULL },
		{ "SelectDead", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, SelectDead), NULL },
		{ "SearchOpenXY", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, SearchOpenXY), NULL },
		{ "TargetPet", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, TargetPet), NULL },
		{ "TargetAlly", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, TargetAlly), NULL },
		{ "AttackNoMana", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, AttackNoMana), NULL },
		{ "range", EXCEL_TYPE_STRING, 7, offsetof(SKILLSTXT, range), NULL },
		{ "reqlevel", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, reqlevel), NULL },
		{ "reqstr", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, reqstr), NULL },
		{ "reqdex", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, reqdex), NULL },
		{ "reqint", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, reqint), NULL },
		{ "reqvit", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, reqvit), NULL },
		{ "state1", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, state1), NULL },
		{ "state2", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, state2), NULL },
		{ "state3", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, state3), NULL },
		{ "Delay", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Delay), NULL },
		{ "skillpage", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, skillpage), NULL },
		{ "skillrow", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, skillrow), NULL },
		{ "skillcolumn", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, skillcolumn), NULL },
		{ "iconcel", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, iconcel), NULL },
		{ "leftskl", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, leftskl), NULL },
		{ "manashift", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, manashift), NULL },
		{ "mana", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, mana), NULL },
		{ "lvlmana", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, lvlmana), NULL },
		{ "Interrupt", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, Interrupt), NULL },
		{ "InTown", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, InTown), NULL },
		{ "Periodic", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, Periodic), NULL },
		{ "Finishing", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, Finishing), NULL },
		{ "Passive", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, Passive), NULL },
		{ "Param1", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[0]), NULL },
		{ "Param2", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[1]), NULL },
		{ "Param3", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[2]), NULL },
		{ "Param4", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[3]), NULL },
		{ "Param5", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[4]), NULL },
		{ "Param6", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Param[5]), NULL },
		{ "InGame", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, InGame), NULL },
		{ "Open", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Open), NULL },
		{ "Beta", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, Beta), NULL },
		{ "ToHit", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ToHit), NULL },
		{ "LevToHit", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, LevToHit), NULL },
		{ "HitShift", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, HitShift), NULL },
		{ "SrcDam", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, SrcDam), NULL },
		{ "MinDam", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MinDam), NULL },
		{ "MaxDam", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, MaxDam), NULL },
		{ "LevDam1", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, LevDam[0]), NULL },
		{ "LevDam2", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, LevDam[1]), NULL },
		{ "LevDam3", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, LevDam[2]), NULL },
		{ "EMin", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMin), NULL },
		{ "EMax", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMax), NULL },
		{ "ELev1", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELev[0]), NULL },
		{ "ELev2", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELev[1]), NULL },
		{ "ELev3", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELev[2]), NULL },
		{ "ELen", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELen), NULL },
		{ "ELevLen1", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELevLen[0]), NULL },
		{ "ELevLen2", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELevLen[1]), NULL },
		{ "ELevLen3", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELevLen[2]), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTSKILLSTXT ptSkills;
	PTSKILLSTXT ptSkill;
	int nMode;
	int nMonMode;
	int fMonster;
	int nRange;
	int i;
	int k;

	sgtDataTables.ptSkillsIndex = ExcelIndexCreate();
	sgtDataTables.ptSkillsTxt = (PTSKILLSTXT)DataTblsAllocAndTokenize(hArchive, "skills", tDesc, &sgtDataTables.nNumSkills, sizeof(SKILLSTXT));
	ptSkills = sgtDataTables.ptSkillsTxt;
	ptSkill = ptSkills;
	for (i = 0; i < sgtDataTables.nNumSkills; ptSkills++, ptSkill++, i++)
	{
		ptSkills->dwSkillId = i;

		ptSkill->ptReqSkill1 = ptSkill->reqskill1 >= 0 ? &sgtDataTables.ptSkillsTxt[ptSkill->reqskill1] : NULL;
		ptSkill->ptReqSkill2 = ptSkill->reqskill2 >= 0 ? &sgtDataTables.ptSkillsTxt[ptSkill->reqskill2] : NULL;
		ptSkill->ptReqSkill3 = ptSkill->reqskill3 >= 0 ? &sgtDataTables.ptSkillsTxt[ptSkill->reqskill3] : NULL;

		fMonster = ptSkill->monster;
		nMonMode = DataTblsGetMonAnimMode(ptSkill->monanim);
		if (fMonster)
			nMode = 18;
		else
		{
			nMode = 10;
			if (ptSkill->anim[0] == 'a')
			{
				nMode = 7;
				if (ptSkill->anim[1] == '2')
					nMode = 8;
			}
			if (ptSkill->anim[0] == 'k')
				nMode = 12;
			if (ptSkill->anim[0] == 't')
				nMode = 11;
			if (ptSkill->anim[0] == 'r')
				nMode = 3;
			if (ptSkill->anim[0] == 's')
			{
				if (ptSkill->anim[1] == 'e')
					nMode = 18;
				else if (ptSkill->anim[1] == 'k')
				{
					if (ptSkill->anim[2] == '1')
						nMode = 13;
					if (ptSkill->anim[2] == '2')
						nMode = 14;
					if (ptSkill->anim[2] == '3')
						nMode = 15;
					if (ptSkill->anim[2] == '4')
						nMode = 16;
				}
			}
		}
		ptSkill->dwAnimMode = nMode;
		ptSkill->dwMonAnimMode = nMonMode;

		switch (ptSkills->range[0])
		{
		case 'b':
			nRange = 3;
			break;
		case 'h':
			nRange = 1;
			break;
		case 'r':
			nRange = 2;
			break;
		case 'l':
			nRange = 4;
			break;
		default:
			nRange = 0;
			break;
		}
		ptSkill->dwRangeType = nRange;

		ptSkill->dwNeedsShield = 0;
		ptSkill->dwNotBow = 0;
		for (k = 0; k < 6; k++)
		{
			switch (ptSkill->itemclass[k])
			{
			case 544694817:
				ptSkill->dwNotBow = 1;
				break;
			case 543453994:
				ptSkill->dwNeedsShield = 1;
				break;
			}
		}

		ptSkill->state1 = DataTblsGetRestrictedState(ptSkill->state1);
		ptSkill->state2 = DataTblsGetRestrictedState(ptSkill->state2);
		ptSkill->state3 = DataTblsGetRestrictedState(ptSkill->state3);
	}
}
