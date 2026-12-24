#define D2_THIS_FILE "C:\\D2\\Source\\D2Common\\DATATBLS\\DataTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>

struct DATATABLES
{
 	PTCHARSTATSTXT	ptCharStatsTxt;
 	PTSKILLSTXT	ptSkillsTxt;
 	int			nNumSkills;
 	PTANIMDATATBL	ptAnimData;
 	PTEXPERIENCETXT	ptExperienceTxt;
 	PTDIFFICULTYLEVELSTXT	ptDifficultyLevelsTxt;
 	int			nNumDifficultyLevels;
	BOOL		bCompiledTables;
};
typedef struct DATATABLES DATATABLES;
DATATABLES sgtDataTables;

#define MAX_SKILL_RESTRICTED_STATES		2
static const int sgcnRestrictedStates[MAX_SKILL_RESTRICTED_STATES] =
{
	0, 0,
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
#line 501
	D2ASSERT(nLoadedValue < MAX_SKILL_RESTRICTED_STATES);
	return sgcnRestrictedStates[nLoadedValue];
}

static PTSKILLSTXT DataTblsFindSkillRow(PTSKILLSTXT ptSkills, int nRows, char *szName)
{
	PTSKILLSTXT ptRow;
	DWORD j;

	if (szName[0])
	{
		ptRow = ptSkills;
		for (j = 0; j < (DWORD)nRows; ptRow++, j++)
		{
			if (!strcmp(ptRow->skill, szName))
				return ptRow;
		}
	}
	return NULL;
}

extern int DataTblsGetMonAnimMode(char *szAnim);   __inline int DataTblsGetMonAnimMode(char *szAnim)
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

static void __fastcall DataTblsLoadSkills(HD2ARCHIVE hArchive);

static void __fastcall DataTblsLoadCharStats(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tCharStatsDesc[] =
	{
		{ "class", EXCEL_TYPE_STRING, 15, offsetof(CHARSTATSTXT, Class) },
		{ "str", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, str) },
		{ "dex", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, dex) },
		{ "vit", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, vit) },
		{ "int", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, Int) },
		{ "hpadd", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, hpadd) },
		{ "PercentStr", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, PercentStr) },
		{ "PercentDex", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, PercentDex) },
		{ "PercentVit", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, PercentVit) },
		{ "PercentInt", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, PercentInt) },
		{ "ManaRegen", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, ManaRegen) },
		{ "ToHitFactor", EXCEL_TYPE_DWORD, 0, offsetof(CHARSTATSTXT, ToHitFactor) },
		{ "WalkVelocity", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, WalkVelocity) },
		{ "RunVelocity", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, RunVelocity) },
		{ "RunDrain", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, RunDrain) },
		{ "LifePerLevel", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, LifePerLevel) },
		{ "StaminaPerLevel", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, StaminaPerLevel) },
		{ "ManaPerLevel", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, ManaPerLevel) },
		{ "LifePerVitality", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, LifePerVitality) },
		{ "StaminaPerVitality", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, StaminaPerVitality) },
		{ "ManaPerMagic", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, ManaPerMagic) },
		{ "BlockFactor", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, BlockFactor) },
		{ "StartSkill", EXCEL_TYPE_DWORD, 0, offsetof(CHARSTATSTXT, StartSkill) },
		{ "basewclass", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, basewclass) },
		{ "item1loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item1loc) },
		{ "item2loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item2loc) },
		{ "item3loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item3loc) },
		{ "item4loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item4loc) },
		{ "item5loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item5loc) },
		{ "item6loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item6loc) },
		{ "item7loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item7loc) },
		{ "item8loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item8loc) },
		{ "item9loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item9loc) },
		{ "item10loc", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item10loc) },
		{ "item1", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item1) },
		{ "item1count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item1count) },
		{ "item2", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item2) },
		{ "item2count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item2count) },
		{ "item3", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item3) },
		{ "item3count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item3count) },
		{ "item4", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item4) },
		{ "item4count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item4count) },
		{ "item5", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item5) },
		{ "item5count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item5count) },
		{ "item6", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item6) },
		{ "item6count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item6count) },
		{ "item7", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item7) },
		{ "item7count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item7count) },
		{ "item8", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item8) },
		{ "item8count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item8count) },
		{ "item9", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item9) },
		{ "item9count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item9count) },
		{ "item10", EXCEL_TYPE_CODE, 0, offsetof(CHARSTATSTXT, item10) },
		{ "item10count", EXCEL_TYPE_BYTE, 0, offsetof(CHARSTATSTXT, item10count) },
		{ "end", EXCEL_TYPE_END, 0, 0 },
	};
	int nRows;

	sgtDataTables.ptCharStatsTxt = (PTCHARSTATSTXT)DataTblsAllocAndTokenize(hArchive, "charstats", tCharStatsDesc, &nRows, sizeof(CHARSTATSTXT));
	DataTblsResolveNames(sgtDataTables.ptCharStatsTxt, nRows, sizeof(CHARSTATSTXT), offsetof(CHARSTATSTXT, Class), offsetof(CHARSTATSTXT, wszClassName), 16);
}

static void __fastcall DataTblsLoadSkills(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "skill", EXCEL_TYPE_STRING, 30, offsetof(SKILLSTXT, skill), NULL },
		{ "charclass", EXCEL_TYPE_STRING, 30, offsetof(SKILLSTXT, charclass), NULL },
		{ "reqskill1", EXCEL_TYPE_STRING, 30, offsetof(SKILLSTXT, reqskill1), NULL },
		{ "reqskill2", EXCEL_TYPE_STRING, 30, offsetof(SKILLSTXT, reqskill2), NULL },
		{ "reqskill3", EXCEL_TYPE_STRING, 30, offsetof(SKILLSTXT, reqskill3), NULL },
		{ "EType", EXCEL_TYPE_BYTE, 0, offsetof(SKILLSTXT, EType), NULL },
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
		{ "LevDam", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, LevDam), NULL },
		{ "EMin", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMin), NULL },
		{ "EMax", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, EMax), NULL },
		{ "ELev", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELev), NULL },
		{ "ELen", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELen), NULL },
		{ "ELevLen", EXCEL_TYPE_DWORD, 0, offsetof(SKILLSTXT, ELevLen), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTSKILLSTXT ptSkills;
	PTSKILLSTXT ptSkill;
	int nMode;
	int nMonMode;
	int nRange;
	int i;
	DWORD j;
	int k;

	ptSkills = (PTSKILLSTXT)DataTblsAllocAndTokenize(hArchive, "skills", tDesc, &sgtDataTables.nNumSkills, sizeof(SKILLSTXT));
	sgtDataTables.ptSkillsTxt = ptSkills;
	ptSkill = ptSkills;
	for (i = 0; i < sgtDataTables.nNumSkills; ptSkills++, ptSkill++, i++)
	{
		ptSkills->dwSkillId = i;

		ptSkill->ptReqSkill1 = DataTblsFindSkillRow(sgtDataTables.ptSkillsTxt, sgtDataTables.nNumSkills, ptSkill->reqskill1);
		ptSkill->ptReqSkill2 = DataTblsFindSkillRow(sgtDataTables.ptSkillsTxt, sgtDataTables.nNumSkills, ptSkill->reqskill2);
		ptSkill->ptReqSkill3 = DataTblsFindSkillRow(sgtDataTables.ptSkillsTxt, sgtDataTables.nNumSkills, ptSkill->reqskill3);

		nMonMode = DataTblsGetMonAnimMode(ptSkill->monanim);

		if (!strncmp(ptSkill->charclass, "monst", 5))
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

		switch (ptSkill->range[0])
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

PTDIFFICULTYLEVELSTXT __stdcall DataTblsGetDifficultyLevel(int nDifficultyLevel)
{
#line 725
	D2ASSERT(nDifficultyLevel < sgtDataTables.nNumDifficultyLevels && nDifficultyLevel >= 0);
	return &sgtDataTables.ptDifficultyLevelsTxt[nDifficultyLevel];
}

void __stdcall DataTblsNothing(DWORD dwUnused1, DWORD dwUnused2, DWORD dwUnused3, DWORD dwUnused4)
{
}

void * __stdcall DataTblsLoadExcelFile(HD2ARCHIVE hArchive, const char *pszName, const char *pszExt, int *pnSize)
{
	char szPath[MAX_PATH];

	wsprintfA(szPath, "%s\\%s%s", "DATA\\GLOBAL\\EXCEL", pszName, pszExt);
#line 753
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

	if (sgtDataTables.bCompiledTables)
		pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, pszName, ".bin", &nSize);
	else if (_stricmp(pszName, "leveldefs") == 0)
		pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, "levels", ".txt", &nSize);
	else
		pbData = (BYTE *)DataTblsLoadExcelFile(hArchive, pszName, ".txt", &nSize);
#line 917
	D2ASSERT(pbData);
	if (sgtDataTables.bCompiledTables)
	{
		nRows = *(int *)pbData;
		pRecords = pbData + 4;
	}
	else
	{
		hExcel = ExcelOpen(pbData, nSize);
		nRows = (int)ExcelGetRowCount(hExcel);
		nByteSize = nRows * nStride;
#line 935
		pRecords = D2ALLOCPOOL(NULL, nByteSize);
		memset(pRecords, 0, nByteSize);
		ExcelReadRecords(hExcel, pDescriptors, pRecords, nRows, nStride);
		ExcelClose(hExcel);
	}
	if (pnRows)
		*pnRows = nRows;
	return pRecords;
}

void __stdcall DataTblsFreeBlock(void *pbBuffer)
{
#line 952
	D2ASSERT(pbBuffer);
	if (sgtDataTables.bCompiledTables)
#line 957
		D2FREEPOOL(NULL, (BYTE *)pbBuffer - 4);
	else
#line 959
		D2FREEPOOL(NULL, pbBuffer);
}

void __stdcall DataTblsFreeAll(void)
{
	DataTblsFreeBlock(sgtDataTables.ptCharStatsTxt);
	MissileTblsFree();
	OverlayTblsFree();
	DataTblsFreeBlock(sgtDataTables.ptSkillsTxt);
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
	ItemTblsFreeItemStatCost();
	ItemTblsFreeGamble();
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
	ArenaFreeCharTemplate();
	TokTblsFreeNothing();
	DataTblsFreeBlock(sgtDataTables.ptDifficultyLevelsTxt);
}

void __stdcall DataTblsLoadAll(HD2ARCHIVE hArchive, DWORD dwLoadFiles, DWORD dwLoadSubFiles)
{
	DataTblsLoadCharStats(hArchive);
	DataTblsLoadSkills(hArchive);
	MissileTblsLoad(hArchive);
	OverlayTblsLoad(hArchive);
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
	ItemTblsLoadItemRatio(hArchive);
	ItemTblsLoadItemStatCost(hArchive);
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
			{ "end", EXCEL_TYPE_END, 0, 0, NULL },
		};

		sgtDataTables.ptExperienceTxt = (PTEXPERIENCETXT)DataTblsAllocAndTokenize(hArchive, "experience", tDesc, NULL, sizeof(EXPERIENCETXT));
	}
	sgtDataTables.ptAnimData = AnimTblsLoad(hArchive);
	MonsterTblsLoadMonStats(hArchive);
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
	MonsterTblsLoadMonItemPercent(hArchive);
	MonsterTblsLoadSuperUniques(hArchive);
	TokTblsLoadNothing(hArchive);
	{
		EXCELCOLDESC tDesc[] =
		{
			{ "ResistPenalty", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, ResistPenalty), NULL },
			{ "DeathExpPenalty", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, DeathExpPenalty), NULL },
			{ "UberCodeOddsNormal", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, UberCodeOddsNormal), NULL },
			{ "UberCodeOddsGood", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, UberCodeOddsGood), NULL },
			{ "MonsterSkillBonus", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, MonsterSkillBonus), NULL },
			{ "MonsterFreezeDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, MonsterFreezeDivisor), NULL },
			{ "MonsterColdDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, MonsterColdDivisor), NULL },
			{ "AiCurseDivisor", EXCEL_TYPE_DWORD, 0, offsetof(DIFFICULTYLEVELSTXT, AiCurseDivisor), NULL },
			{ "end", EXCEL_TYPE_END, 0, 0, NULL },
		};

		sgtDataTables.ptDifficultyLevelsTxt = (PTDIFFICULTYLEVELSTXT)DataTblsAllocAndTokenize(hArchive, "difficultylevels", tDesc, &sgtDataTables.nNumDifficultyLevels, sizeof(DIFFICULTYLEVELSTXT));
#line 717
		D2ASSERT(sgtDataTables.nNumDifficultyLevels == NUM_DIFFICULTY_LEVELS);
	}
}
