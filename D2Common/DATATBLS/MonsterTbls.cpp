#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\DATATBLS\\MonsterTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>
#include "StormImports.h"
extern "C" DWORD __fastcall FogOrdinal10227(void);

extern "C" int __cdecl StormOrdinal578(char *, DWORD, const char *, ...);
#define SStrPrintf StormOrdinal578

struct MONITEMPERCENTDATATBLDESC
{
	int nSize;
	PTMONITEMPERCENTTXT ptPercent;
};
typedef struct MONITEMPERCENTDATATBLDESC MONITEMPERCENTDATATBLDESC;

struct MONSTATSRUN
{
	int nRunCount;
	int nRunIndex;
};
typedef struct MONSTATSRUN MONSTATSRUN, *PTMONSTATSRUN;
static MONITEMPERCENTDATATBLDESC sgtMonItemPercentDataTblDesc = {0};
PTMONSTATSRUN gptMonStatsRuns = NULL;
int gnMonStatsRunsUnread = 0;
int gnUniqueTitle = 0;
PTUNIQUENAMETXT gptUniqueTitleTxt = NULL;
int gnUniquePrefix = 0;
PTUNIQUENAMETXT gptUniquePrefixTxt = NULL;
int gnUniqueSuffix = 0;
PTUNIQUENAMETXT gptUniqueSuffixTxt = NULL;
int gnUniqueAppellation = 0;
PTUNIQUENAMETXT gptUniqueAppellationTxt = NULL;
static PTMONSTATS sgptMonsterInitStats = NULL;
static int sgnMonsterInitStats = 0;
PTSUPERUNIQUESTXT gptSuperUniquesTxt = NULL; static DWORD sgadwMonsterTblsUnused[3] = { 0 };
int gnSuperUniques = 0;

BOOL __stdcall MonsterTblsGetRun(int nClass, int *pnRunCount, int *pnRunIndex)
{
	PTMONSTATSRUN ptRun = &gptMonStatsRuns[nClass];

	*pnRunCount = ptRun->nRunCount;
	*pnRunIndex = ptRun->nRunIndex;
	switch (nClass)
	{
	case 274:
	case 275:
	case 276:
	case 277:
	case 379:
	case 380:
	case 381:
	case 382:
	case 383:
	case 384:
	case 385:
	case 386:
	case 387:
	case 388:
	case 389:
	case 390:
		return TRUE;
	}
	return FALSE;
}

static __inline void MonsterTblsInitSpeeds(int nSize)
{
	DWORD dwLastToken;
	DWORD dwSpeed;
	DWORD dwRunSpeed;
	DWORD dwVelocity;
	DWORD dwThisVelocity;
	DWORD dwToken;
	int i;

#line 53
	D2ASSERT(sgptMonsterInitStats);
	dwSpeed = 0;
	dwLastToken = 0;
	dwVelocity = 0;
	dwRunSpeed = 0;
	for (i = 0; i < nSize; i++)
	{
		dwToken = (TokTblsGetMonsterToken(i, 0))->token;
		if (dwToken != dwLastToken)
		{
			dwLastToken = dwToken;
			dwSpeed = AnimTblsFindSequence(0, (DWORD)i, 2, 1, 0)->dwSpeed;
			sgptMonsterInitStats[i].nWalkAnimRate = (int)dwSpeed;
			dwVelocity = (DWORD)sgptMonsterInitStats[i].nVelocity;
			if (i >= 410)
				dwRunSpeed = AnimTblsFindSequence(0, (DWORD)i, 15, 1, 0)->dwSpeed;
			else
				dwRunSpeed = dwSpeed / 2;
			sgptMonsterInitStats[i].nRunAnimRate = (int)dwRunSpeed;
		}
		else
		{
			dwThisVelocity = (DWORD)sgptMonsterInitStats[i].nVelocity;
			if (dwVelocity)
			{
				sgptMonsterInitStats[i].nWalkAnimRate = (int)(dwThisVelocity * dwSpeed / dwVelocity);
				sgptMonsterInitStats[i].nRunAnimRate = (int)(dwThisVelocity * dwRunSpeed / dwVelocity);
			}
			else
			{
				sgptMonsterInitStats[i].nWalkAnimRate = (int)dwSpeed;
				sgptMonsterInitStats[i].nRunAnimRate = (int)dwRunSpeed;
			}
		}
	}
}

void __fastcall MonsterTblsLoadMonStats(HD2ARCHIVE hArchive)
{
	PTMONSTATS ptCrawl;
	EXCELCOLDESC tDesc[] =
		{
			{ "Class", EXCEL_TYPE_STRING, 59, offsetof(MONSTATS, Class), NULL },
			{ "Descriptor", EXCEL_TYPE_STRING, 59, offsetof(MONSTATS, Descriptor), NULL },
			{ "BaseId", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, nBaseId), NULL },
			{ "Spawned", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Spawned), NULL },
			{ "Code", EXCEL_TYPE_STRING, 4, offsetof(MONSTATS, Code), NULL },
			{ "NoMap", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, NoMap), NULL },
			{ "SizeX", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, dwSizeX), NULL },
			{ "SizeY", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, SizeY), NULL },
			{ "Height", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Height), NULL },
			{ "NoOverlays", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, NoOverlays), NULL },
			{ "OverlayHeight", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, OverlayHeight), NULL },
			{ "Velocity", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, nVelocity), NULL },
			{ "Run", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Run), NULL },
			{ "CanStealFrom", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, CanStealFrom), NULL },
			{ "ColdEffect", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ColdEffect), NULL },
			{ "Level", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Level[0]), NULL },
			{ "Level(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Level[1]), NULL },
			{ "Level(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Level[2]), NULL },
			{ "MeleeRng", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bMeleeRng), NULL },
			{ "Rarity", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Rarity), NULL },
			{ "MinGrp", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bMinGrp), NULL },
			{ "MaxGrp", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bMaxGrp), NULL },
			{ "HD", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, HD), NULL },
			{ "TR", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TR), NULL },
			{ "LG", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LG), NULL },
			{ "RA", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, RA), NULL },
			{ "LA", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LA), NULL },
			{ "RH", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, RH), NULL },
			{ "LH", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LH), NULL },
			{ "SH", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SH), NULL },
			{ "S1", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[0]), NULL },
			{ "S2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[1]), NULL },
			{ "S3", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[2]), NULL },
			{ "S4", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[3]), NULL },
			{ "S5", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[4]), NULL },
			{ "S6", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[5]), NULL },
			{ "S7", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[6]), NULL },
			{ "S8", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[7]), NULL },
			{ "TotalPieces", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TotalPieces), NULL },
			{ "BaseW", EXCEL_TYPE_CODE, 0, offsetof(MONSTATS, BaseW), NULL },
			{ "AIParam1", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, AIParam[0]), NULL },
			{ "AIParam2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, AIParam[1]), NULL },
			{ "AIParam3", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, AIParam[2]), NULL },
			{ "AIParam4", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, AIParam[3]), NULL },
			{ "AIParam5", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, AIParam[4]), NULL },
			{ "ModeDH", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeDH), NULL },
			{ "ModeN", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeN), NULL },
			{ "ModeW", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeW), NULL },
			{ "ModeGH", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeGH), NULL },
			{ "ModeA1", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeA1), NULL },
			{ "ModeA2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeA2), NULL },
			{ "ModeB", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeB), NULL },
			{ "ModeC", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeC), NULL },
			{ "ModeS1", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeS1), NULL },
			{ "ModeS2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeS2), NULL },
			{ "ModeS3", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeS3), NULL },
			{ "ModeS4", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeS4), NULL },
			{ "ModeDD", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeDD), NULL },
			{ "ModeKB", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeKB), NULL },
			{ "ModeSQ", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeSQ), NULL },
			{ "ModeRN", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeRN), NULL },
			{ "ElMode", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ElMode), NULL },
			{ "ElType", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ElType), NULL },
			{ "ElPct", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ElPct), NULL },
			{ "ElMinD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, ElMinD), NULL },
			{ "ElMaxD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, ElMaxD), NULL },
			{ "ElDur", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, ElDur), NULL },
			{ "MissA1", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissA1), NULL },
			{ "MissA2", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissA2), NULL },
			{ "MissS1", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, dwMissS1), NULL },
			{ "MissS2", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissS2), NULL },
			{ "MissS3", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissS3), NULL },
			{ "MissS4", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissS4), NULL },
			{ "MissC", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissC), NULL },
			{ "MissSQ", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissSQ), NULL },
			{ "A1Move", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, A1Move), NULL },
			{ "A2Move", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, A2Move), NULL },
			{ "S1Move", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S1Move), NULL },
			{ "S2Move", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S2Move), NULL },
			{ "S3Move", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S3Move), NULL },
			{ "S4Move", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S4Move), NULL },
			{ "CMove", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bCMove), NULL },
			{ "Align", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bAlign), NULL },
			{ "IsMelee", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bIsMelee), NULL },
			{ "IsSel", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, IsSel), NULL },
			{ "IsSel2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, IsSel2), NULL },
			{ "NeverSel", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, NeverSel), NULL },
			{ "CorpseSel", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, CorpseSel), NULL },
			{ "IsAtt", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bIsAtt), NULL },
			{ "IsNPC", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bIsNPC), NULL },
			{ "IsCritter", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bIsCritter), NULL },
			{ "InTown", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bInTown), NULL },
			{ "Bleed", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Bleed), NULL },
			{ "Shadow", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Shadow), NULL },
			{ "Light", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Light), NULL },
			{ "NoUniqueShift", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, NoUniqueShift), NULL },
			{ "CompositeDeath", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, CompositeDeath), NULL },
			{ "Skill1", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Skill1), NULL },
			{ "Skill1Seq", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill1Seq), NULL },
			{ "Skill1Lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill1Lvl), NULL },
			{ "Skill2", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Skill2), NULL },
			{ "Skill2Seq", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill2Seq), NULL },
			{ "Skill2Lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill2Lvl), NULL },
			{ "Skill3", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Skill3), NULL },
			{ "Skill3Seq", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill3Seq), NULL },
			{ "Skill3Lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill3Lvl), NULL },
			{ "Skill4", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Skill4), NULL },
			{ "Skill4Seq", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill4Seq), NULL },
			{ "Skill4Lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill4Lvl), NULL },
			{ "Skill5", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Skill5), NULL },
			{ "Skill5Seq", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill5Seq), NULL },
			{ "Skill5Lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill5Lvl), NULL },
			{ "LightR", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LightR), NULL },
			{ "LightG", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LightG), NULL },
			{ "LightB", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LightB), NULL },
			{ "DamageResist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, DamageResist[0]), NULL },
			{ "DamageResist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, DamageResist[1]), NULL },
			{ "DamageResist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, DamageResist[2]), NULL },
			{ "MagicResist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, MagicResist[0]), NULL },
			{ "MagicResist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, MagicResist[1]), NULL },
			{ "MagicResist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, MagicResist[2]), NULL },
			{ "FireResist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, FireResist[0]), NULL },
			{ "FireResist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, FireResist[1]), NULL },
			{ "FireResist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, FireResist[2]), NULL },
			{ "LightResist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LightResist[0]), NULL },
			{ "LightResist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LightResist[1]), NULL },
			{ "LightResist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LightResist[2]), NULL },
			{ "ColdResist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ColdResist[0]), NULL },
			{ "ColdResist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ColdResist[1]), NULL },
			{ "ColdResist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ColdResist[2]), NULL },
			{ "PoisonResist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, PoisonResist[0]), NULL },
			{ "PoisonResist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, PoisonResist[1]), NULL },
			{ "PoisonResist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, PoisonResist[2]), NULL },
			{ "DamageRegen", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, nDamageRegen), NULL },
			{ "eLUndead", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bLUndead), NULL },
			{ "eHUndead", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bHUndead), NULL },
			{ "eDemon", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, eDemon), NULL },
			{ "eMagicUsing", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, eMagicUsing), NULL },
			{ "eLarge", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, eLarge), NULL },
			{ "eSmall", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, eSmall), NULL },
			{ "eFlying", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bFlying), NULL },
			{ "eOpenDoors", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bOpenDoors), NULL },
			{ "eBoss", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, eBoss), NULL },
			{ "eSpawnCol", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bSpawnCol), NULL },
			{ "PixHeight", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, PixHeight), NULL },
			{ "Interact", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bInteract), NULL },
			{ "MinHP", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, anMinHP[0]), NULL },
			{ "MinHP(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, anMinHP[1]), NULL },
			{ "MinHP(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, anMinHP[2]), NULL },
			{ "MaxHP", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MaxHP[0]), NULL },
			{ "MaxHP(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MaxHP[1]), NULL },
			{ "MaxHP(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MaxHP[2]), NULL },
			{ "AC", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, AC[0]), NULL },
			{ "AC(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, AC[1]), NULL },
			{ "AC(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, AC[2]), NULL },
			{ "Exp", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Exp[0]), NULL },
			{ "Exp(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Exp[1]), NULL },
			{ "Exp(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Exp[2]), NULL },
			{ "ToBlock", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bToBlock), NULL },
			{ "A1MinD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, pnAttack1MinDamage[0]), NULL },
			{ "A1MinD(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, pnAttack1MinDamage[1]), NULL },
			{ "A1MinD(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, pnAttack1MinDamage[2]), NULL },
			{ "A1MaxD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, pnAttack1MaxDamage[0]), NULL },
			{ "A1MaxD(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, pnAttack1MaxDamage[1]), NULL },
			{ "A1MaxD(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, pnAttack1MaxDamage[2]), NULL },
			{ "A1ToHit", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A1ToHit[0]), NULL },
			{ "A1ToHit(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A1ToHit[1]), NULL },
			{ "A1ToHit(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A1ToHit[2]), NULL },
			{ "A2MinD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2MinD[0]), NULL },
			{ "A2MinD(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2MinD[1]), NULL },
			{ "A2MinD(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2MinD[2]), NULL },
			{ "A2MaxD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2MaxD[0]), NULL },
			{ "A2MaxD(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2MaxD[1]), NULL },
			{ "A2MaxD(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2MaxD[2]), NULL },
			{ "A2ToHit", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2ToHit[0]), NULL },
			{ "A2ToHit(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2ToHit[1]), NULL },
			{ "A2ToHit(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2ToHit[2]), NULL },
			{ "S1MinD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1MinD[0]), NULL },
			{ "S1MinD(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1MinD[1]), NULL },
			{ "S1MinD(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1MinD[2]), NULL },
			{ "S1MaxD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1MaxD[0]), NULL },
			{ "S1MaxD(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1MaxD[1]), NULL },
			{ "S1MaxD(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1MaxD[2]), NULL },
			{ "S1ToHit", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1ToHit[0]), NULL },
			{ "S1ToHit(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1ToHit[1]), NULL },
			{ "S1ToHit(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1ToHit[2]), NULL },
			{ "SpawnComponents", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bSpawnComponents), NULL },
			{ "Soft", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bSoft), NULL },
			{ "Heart", EXCEL_TYPE_CODE, 0, offsetof(MONSTATS, Heart), NULL },
			{ "BodyPart", EXCEL_TYPE_CODE, 0, offsetof(MONSTATS, BodyPart), NULL },
			{ "TreasureClass1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSTATS, TreasureClass[0][0]), &sgtDataTables.ptTreasureClassIndex },
			{ "TreasureClass2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSTATS, TreasureClass[0][1]), &sgtDataTables.ptTreasureClassIndex },
			{ "TreasureClass3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSTATS, TreasureClass[0][2]), &sgtDataTables.ptTreasureClassIndex },
			{ "TreasureClass4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSTATS, TreasureClass[0][3]), &sgtDataTables.ptTreasureClassIndex },
			{ "TreasureClass1(N)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSTATS, TreasureClass[1][0]), &sgtDataTables.ptTreasureClassIndex },
			{ "TreasureClass2(N)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSTATS, TreasureClass[1][1]), &sgtDataTables.ptTreasureClassIndex },
			{ "TreasureClass3(N)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSTATS, TreasureClass[1][2]), &sgtDataTables.ptTreasureClassIndex },
			{ "TreasureClass4(N)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSTATS, TreasureClass[1][3]), &sgtDataTables.ptTreasureClassIndex },
			{ "TreasureClass1(H)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSTATS, TreasureClass[2][0]), &sgtDataTables.ptTreasureClassIndex },
			{ "TreasureClass2(H)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSTATS, TreasureClass[2][1]), &sgtDataTables.ptTreasureClassIndex },
			{ "TreasureClass3(H)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSTATS, TreasureClass[2][2]), &sgtDataTables.ptTreasureClassIndex },
			{ "TreasureClass4(H)", EXCEL_TYPE_NAMETODWORD, 0, offsetof(MONSTATS, TreasureClass[2][3]), &sgtDataTables.ptTreasureClassIndex },
			{ "SpawnPctBonus", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bSpawnPctBonus), NULL },
			{ "Killable", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bKillable), NULL },
			{ "Switch", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bSwitch), NULL },
			{ "Restore", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bRestore), NULL },
			{ "NeverCount", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bNeverCount), NULL },
			{ "HitClass", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, HitClass), NULL },
			{ "SplEndDeath", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SplEndDeath), NULL },
			{ "SplGetModeChart", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SplGetModeChart), NULL },
			{ "SplEndGeneric", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SplEndGeneric), NULL },
			{ "SplClientEnd", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SplClientEnd), NULL },
			{ "DeadCollision", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bDeadCollision), NULL },
			{ "UnflatDead", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, UnflatDead), NULL },
			{ "BloodLocal", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, BloodLocal), NULL },
			{ "DeathDamage", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bDeathDamage), NULL },
			{ "PetIgnore", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bPetIgnore), NULL },
			{ "NoGfxHitTest", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, NoGfxHitTest), NULL },
			{ "HitTestTop", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, HitTestTop), NULL },
			{ "HitTestLeft", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, HitTestLeft), NULL },
			{ "HitTestWidth", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, HitTestWidth), NULL },
			{ "HitTestHeight", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, HitTestHeight), NULL },
			{ "AutomapCel", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, AutomapCel), NULL },
			{ "GenericSpawn", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, GenericSpawn), NULL },
			{ "SparsePopulate", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SparsePopulate), NULL },
			{ "Zoo", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Zoo), NULL },
			{ "ObjectCollision", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ObjectCollision), NULL },
			{ "Inert", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Inert), NULL },
			{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int nSize;
	PTMONSTATSRUN ptRun;
	int nBaseId;
	int nCount;
	int i;
	DWORD j;
	int k;

	sgptMonsterInitStats = (PTMONSTATS)DataTblsAllocAndTokenize(hArchive, "monstats", tDesc, &nSize, sizeof(MONSTATS));
	sgnMonsterInitStats = nSize;
	for (i = 0; i < nSize; i++)
	{
		memset(sgptMonsterInitStats[i].awName, 0, 60);
		memset(sgptMonsterInitStats[i].awDescriptor, 0, 60);
		(void)D2LangUnicodestrncpy(sgptMonsterInitStats[i].awName, StrGetStringByKey(sgptMonsterInitStats[i].Class), 60);
		(void)D2LangUnicodestrncpy(sgptMonsterInitStats[i].awDescriptor, StrGetStringByKey(sgptMonsterInitStats[i].Descriptor), 60);
		sgptMonsterInitStats[i].Rarity++;
	}
	j = nSize;
#line 119
	ptRun = (PTMONSTATSRUN)D2ALLOCPOOL(NULL, nSize * sizeof(MONSTATSRUN));
	gptMonStatsRuns = ptRun;
	ptCrawl = sgptMonsterInitStats;
#line 124
	D2ASSERT(ptCrawl != NULL);
	nBaseId = ptCrawl->nBaseId;
	nCount = 0;
	for (; j > 0; j--)
	{
		if (nBaseId != ptCrawl->nBaseId)
		{
			nBaseId = ptCrawl->nBaseId;
			for (k = 0; k < nCount; k++)
			{
				ptRun->nRunCount = nCount;
				ptRun->nRunIndex = k;
				ptRun++;
			}
			nCount = 0;
		}
		nCount++;
		ptCrawl++;
	}
	for (k = 0; k < nCount; k++)
	{
		ptRun->nRunCount = nCount;
		ptRun->nRunIndex = k;
		ptRun++;
	}
	MonsterTblsInitSpeeds(nSize);
}

void __fastcall MonsterTblsFreeMonStats(void)
{
	if (sgptMonsterInitStats)
		DataTblsFreeBlock(sgptMonsterInitStats);
	sgptMonsterInitStats = NULL;
	if (gptMonStatsRuns)
	{
#line 475
		D2FREEPOOL(NULL, gptMonStatsRuns);
	}
	gptMonStatsRuns = NULL;
	if (gptUniqueTitleTxt)
		DataTblsFreeBlock(gptUniqueTitleTxt);
	gptUniqueTitleTxt = NULL;
	if (gptUniquePrefixTxt)
		DataTblsFreeBlock(gptUniquePrefixTxt);
	gptUniquePrefixTxt = NULL;
	if (gptUniqueSuffixTxt)
		DataTblsFreeBlock(gptUniqueSuffixTxt);
	gptUniqueSuffixTxt = NULL;
	if (gptUniqueAppellationTxt)
		DataTblsFreeBlock(gptUniqueAppellationTxt);
	gptUniqueAppellationTxt = NULL;
	if (gptSuperUniquesTxt)
		DataTblsFreeBlock(gptSuperUniquesTxt);
	gptSuperUniquesTxt = NULL;
	gnSuperUniques = 0;
}

PTMONSTATS __stdcall MonsterTblsGetStats(int nClass)
{
#line 503
	D2ASSERT(sgptMonsterInitStats);
	if (nClass >= sgnMonsterInitStats)
		return NULL;
	return &sgptMonsterInitStats[nClass];
}

void __stdcall MonsterTblsSetVelocity(int nClass, int nVelocity)
{
#line 512
	D2ASSERT(sgptMonsterInitStats);
	sgptMonsterInitStats[nClass].nVelocity = nVelocity;
}

void __fastcall MonsterTblsLoadUniqueNames(HD2ARCHIVE hArchive, char *pszName, int nType)
{
	EXCELCOLDESC tDesc[] =
		{
			{"Name", EXCEL_TYPE_STRING, 59, offsetof(UNIQUENAMETXT, Name), NULL},
			{"MonType1", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[0]), NULL},
			{"MonType2", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[1]), NULL},
			{"MonType3", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[2]), NULL},
			{"MonType4", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[3]), NULL},
			{"MonType5", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[4]), NULL},
			{"MonType6", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[5]), NULL},
			{"MonType7", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[6]), NULL},
			{"MonType8", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[7]), NULL},
			{"MonType9", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[8]), NULL},
			{"MonType10", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[9]), NULL},
			{"MonType11", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[10]), NULL},
			{"MonType12", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[11]), NULL},
			{"MonType13", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[12]), NULL},
			{"MonType14", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[13]), NULL},
			{"MonType15", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[14]), NULL},
			{"MonType16", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[15]), NULL},
			{"MonType17", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[16]), NULL},
			{"MonType18", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[17]), NULL},
			{"MonType19", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[18]), NULL},
			{"MonType20", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[19]), NULL},
			{"MonType21", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[20]), NULL},
			{"MonType22", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[21]), NULL},
			{"MonType23", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[22]), NULL},
			{"MonType24", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[23]), NULL},
			{"MonType25", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[24]), NULL},
			{"MonType26", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[25]), NULL},
			{"MonType27", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[26]), NULL},
			{"MonType28", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[27]), NULL},
			{"MonType29", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[28]), NULL},
			{"MonType30", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[29]), NULL},
			{"MonType31", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[30]), NULL},
			{"MonType32", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[31]), NULL},
			{"MonType33", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[32]), NULL},
			{"MonType34", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[33]), NULL},
			{"MonType35", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[34]), NULL},
			{"MonType36", EXCEL_TYPE_BYTE, 0, offsetof(UNIQUENAMETXT, MonType[35]), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};
	int *pnCount;
	PTUNIQUENAMETXT *pptNames;
	int i;

	switch (nType)
	{
	case 0:
		pnCount = &gnUniqueTitle;
		pptNames = &gptUniqueTitleTxt;
		break;
	case 1:
		pnCount = &gnUniquePrefix;
		pptNames = &gptUniquePrefixTxt;
		break;
	case 2:
		pnCount = &gnUniqueSuffix;
		pptNames = &gptUniqueSuffixTxt;
		break;
	default:
		pnCount = &gnUniqueAppellation;
		pptNames = &gptUniqueAppellationTxt;
		break;
	}
	*pptNames = (PTUNIQUENAMETXT)DataTblsAllocAndTokenize(hArchive, pszName, tDesc, pnCount, sizeof(UNIQUENAMETXT));
	for (i = 0; i < *pnCount; i++)
	{
		if (strlen((*pptNames)[i].Name))
		{
			memset((*pptNames)[i].wszName, 0, 60);
			(void)D2LangUnicodestrncpy((*pptNames)[i].wszName, StrGetStringByKey((*pptNames)[i].Name), 59);
		}
	}
}

WORD *__fastcall MonsterTblsGetRandomUniqueTitle(PTUNIT hUnit)
{
	DWORD dwIndex;

	if (gnUniqueTitle)
		dwIndex = SeedRand((struct D2SEED *)&hUnit->tSeed, gnUniqueTitle);
	else
		dwIndex = 0;
	return gptUniqueTitleTxt[dwIndex].wszName;
}

WORD *__fastcall MonsterTblsGetRandomUniquePrefix(PTUNIT hUnit)
{
	DWORD dwIndex;

	if (gnUniquePrefix)
		dwIndex = SeedRand((struct D2SEED *)&hUnit->tSeed, gnUniquePrefix);
	else
		dwIndex = 0;
	return gptUniquePrefixTxt[dwIndex].wszName;
}

WORD *__fastcall MonsterTblsRollUniqueSuffix(PTUNIT hUnit)
{
	DWORD dwIndex;

	if (gnUniqueSuffix)
		dwIndex = SeedRand((struct D2SEED *)&hUnit->tSeed, gnUniqueSuffix);
	else
		dwIndex = 0;
	return gptUniqueSuffixTxt[dwIndex].wszName;
}

WORD *__fastcall MonsterTblsRollUniqueAppellation(PTUNIT hUnit)
{
	DWORD dwIndex;

	if (gnUniqueAppellation)
		dwIndex = SeedRand((struct D2SEED *)&hUnit->tSeed, gnUniqueAppellation);
	else
		dwIndex = 0;
	return gptUniqueAppellationTxt[dwIndex].wszName;
}

PTTREASURECLASSREC __fastcall MonsterTblsAddTreasureClass(const char *pszName)
{
	ExcelIndexAddStr(sgtDataTables.ptTreasureClassIndex, pszName);
	if (sgtDataTables.nTreasureClassExTbl % 16 == 0)
	{
#line 646
		sgtDataTables.ptTreasureClasses = (PTTREASURECLASSREC)ErrorManagerPoolRealloc(NULL, sgtDataTables.ptTreasureClasses, (sgtDataTables.nTreasureClassExTbl + 16) * sizeof(TREASURECLASSREC), D2_THIS_FILE, __LINE__, 0);
	}
	memset(&sgtDataTables.ptTreasureClasses[sgtDataTables.nTreasureClassExTbl], 0, sizeof(TREASURECLASSREC));
	return &sgtDataTables.ptTreasureClasses[sgtDataTables.nTreasureClassExTbl++];
}

void __fastcall MonsterTblsGrowTreasureClass(PTTREASURECLASSREC ptTC, int nNodes)
{
#line 666
	D2ASSERT(ptTC->nNumEntries < nNodes);
#line 669
	ptTC->ptEntries = (PTTREASURECLASSNODE)ErrorManagerPoolRealloc(NULL, ptTC->ptEntries, (ptTC->nNumEntries + 16) * sizeof(TREASURECLASSNODE), D2_THIS_FILE, __LINE__, 0);
	memset(&ptTC->ptEntries[ptTC->nNumEntries], 0, (nNodes - ptTC->nNumEntries) * sizeof(TREASURECLASSNODE));
	ptTC->nNumEntries = nNodes;
}

PTTREASURECLASSNODE __fastcall MonsterTblsAddTreasureClassNode(PTTREASURECLASSREC ptTC)
{
	int nNode;

	nNode = ptTC->nNumEntries;
	MonsterTblsGrowTreasureClass(ptTC, ptTC->nNumEntries + 1);
	ptTC->ptEntries[nNode].nClassicProb = ptTC->nClassicTotal;
	ptTC->ptEntries[nNode].nProb = ptTC->nTotal;
	return &ptTC->ptEntries[nNode];
}

void __fastcall MonsterTblsSetTreasureClassProb(PTTREASURECLASSREC ptTC, PTTREASURECLASSNODE ptNode, int nProb, BOOL bExpansion)
{
	int nNodeIdx;
	int nOldProb;
	int nDelta;
	int i;

	nNodeIdx = ptNode - ptTC->ptEntries;
#line 701
	D2ASSERT(nNodeIdx >= 0 && nNodeIdx < ptTC->nNumEntries);
	if (nNodeIdx == ptTC->nNumEntries - 1)
		nOldProb = ptTC->nTotal - ptNode->nProb;
	else
		nOldProb = ptTC->ptEntries[nNodeIdx + 1].nProb - ptNode->nProb;
	if (nOldProb != nProb)
	{
		nDelta = nProb - nOldProb;
		ptTC->nTotal += nDelta;
		for (i = nNodeIdx + 1; i < ptTC->nNumEntries; i++)
			ptTC->ptEntries[i].nProb += nDelta;
	}
	if (!bExpansion)
	{
		if (nNodeIdx == ptTC->nNumEntries - 1)
			nOldProb = ptTC->nClassicTotal - ptNode->nClassicProb;
		else
			nOldProb = ptTC->ptEntries[nNodeIdx + 1].nClassicProb - ptNode->nClassicProb;
		if (nOldProb != nProb)
		{
			nDelta = nProb - nOldProb;
			ptTC->nClassicTotal += nDelta;
			for (i = nNodeIdx + 1; i < ptTC->nNumEntries; i++)
				ptTC->ptEntries[i].nClassicProb += nDelta;
		}
	}
}

PTTREASURECLASSREC __stdcall MonsterTblsFindTreasureClass(const char *pszName)
{
	int nIndex;

	nIndex = ExcelIndexGetIndexFromStr(sgtDataTables.ptTreasureClassIndex, pszName, 0);
	return nIndex >= 0 ? &sgtDataTables.ptTreasureClasses[nIndex] : NULL;
}

PTTREASURECLASSREC __stdcall MonsterTblsGetTreasureClassRec(int nIndex)
{
	if (nIndex > 0 && nIndex < sgtDataTables.nTreasureClassExTbl)
		return &sgtDataTables.ptTreasureClasses[nIndex];
	return NULL;
}

int __stdcall MonsterTblsGetTreasureClassName(int nIndex, char *pszName)
{
	return ExcelIndexGetCodeFromIndex(sgtDataTables.ptTreasureClassIndex, nIndex, pszName);
}

#define OBJECT_TREASURE_LEVEL_MAX 3

PTTREASURECLASSREC __stdcall MonsterTblsGetChestTreasureClass(int nDifficulty, int nAct, int nIndex)
{
#line 1366
	D2ASSERT(nDifficulty >= 0 && nDifficulty < NUM_DIFFICULTY_LEVELS);
#line 1367
	D2ASSERT(nAct >= 0 && nAct < NUM_ACTS);
#line 1368
	D2ASSERT(nIndex >= 0 && nIndex < OBJECT_TREASURE_LEVEL_MAX);
	return sgtDataTables.aptChestTreasureClass[nDifficulty][nAct][nIndex];
}

static const char *sgcszChestDifficulty[NUM_DIFFICULTY_LEVELS] = { "", " (N)", " (H)" };
static const char *sgcszChestLevel[OBJECT_TREASURE_LEVEL_MAX] = { "A", "B", "C" };

static void __fastcall MonsterTblsLoadTreasureClassEx(HD2ARCHIVE hArchive);

static void __fastcall MonsterTblsAddItemTreasureClasses(void)
{
	char szCode[5];
	char szName[32];
	int *pnItems;
	PTITEMTYPESTXT ptType;
	PTITEMTYPESTXT ptItemType;
	PTTREASURECLASSREC ptTC;
	PTITEMSTXT ptItem;
	PTTREASURECLASSNODE ptNode;
	int nRarity;
	int nProb;
	int nType;
	int nLevel;
	int i;

	pnItems = (int *)ItemTblsGetItemStatsDesc();
	MonsterTblsAddTreasureClass("");
	for (nType = 0; nType < 91; nType++)
	{
		ptType = ItemTblsGetItemType(nType);
		if (ptType == NULL)
			break;
		if (ptType->treasureclass == 0)
			continue;
		for (nLevel = 3; nLevel <= 90; nLevel += 3)
		{
			if (ExcelIndexGetCodeFromIndex(sgtDataTables.ptItemTypesIndex, nType, szCode) == FALSE)
				continue;
			SStrPrintf(szName, sizeof(szName), "%s%d", szCode, nLevel);
			ptTC = MonsterTblsAddTreasureClass(szName);
			if (ptTC == NULL)
				continue;
			ptTC->nPicks = 1;
			for (i = 0; i < *pnItems; i++)
			{
				ptItem = ItemTblsGetItemStats(i);
				if (ptItem == NULL)
					continue;
				if (ptItem->quest != 0)
					continue;
				if (ptItem->spawnable == 0)
					continue;
				if (ITEMSIsAByIndex(i, nType) == FALSE)
					continue;
				if (nType != 38 && ITEMSIsAByIndex(i, 38) != FALSE)
					continue;
				if (ptItem->level <= nLevel - 3)
					continue;
				if (ptItem->level > nLevel)
					continue;
				ptItemType = ItemTblsGetItemType(ptItem->type);
				if (ptItemType == NULL)
					continue;
				nRarity = ptItemType->rarity;
				nProb = max(nRarity, 1);
				ptNode = MonsterTblsAddTreasureClassNode(ptTC);
				ptNode->nIndex = i;
				if (ptItem->version >= 100)
					ptNode->bFlags = ptNode->bFlags | TCNODE_EXPANSION;
				MonsterTblsSetTreasureClassProb(ptTC, ptNode, nProb, ptItem->version >= 100);
			}
			SStrPrintf(szName, sizeof(szName), "%s-%d", szCode, nLevel);
			ptTC = MonsterTblsAddTreasureClass(szName);
			if (ptTC == NULL)
				continue;
			ptTC->nPicks = 1;
			for (i = 0; i < *pnItems; i++)
			{
				ptItem = ItemTblsGetItemStats(i);
				if (ptItem == NULL)
					continue;
				if (ptItem->quest != 0)
					continue;
				if (ptItem->spawnable == 0)
					continue;
				if (ITEMSIsAByIndex(i, nType) == FALSE)
					continue;
				if (nType != 38 && ITEMSIsAByIndex(i, 38) != FALSE)
					continue;
				if (ptItem->level > nLevel)
					continue;
				ptItemType = ItemTblsGetItemType(ptItem->type);
				if (ptItemType == NULL)
					continue;
				nRarity = ptItemType->rarity;
				nProb = max(nRarity, 1);
				ptNode = MonsterTblsAddTreasureClassNode(ptTC);
				ptNode->nIndex = i;
				if (ptItem->version >= 100)
					ptNode->bFlags = ptNode->bFlags | TCNODE_EXPANSION;
				MonsterTblsSetTreasureClassProb(ptTC, ptNode, nProb, ptItem->version >= 100);
			}
		}
	}
}

static __inline void MonsterTblsFindChestTreasureClasses(void)
{
	char szChest[256];
	int i;
	int j;
	int k;

	for (i = 0; i < NUM_DIFFICULTY_LEVELS; i++)
	{
		for (j = 0; j < NUM_ACTS; j++)
		{
			for (k = 0; k < OBJECT_TREASURE_LEVEL_MAX; k++)
			{
				SStrPrintf(szChest, sizeof(szChest), "Act %d%s Chest %s", j + 1, sgcszChestDifficulty[i], sgcszChestLevel[k]);
				sgtDataTables.aptChestTreasureClass[i][j][k] = MonsterTblsFindTreasureClass(szChest);
			}
		}
	}
}

void __fastcall MonsterTblsLoadTreasureClass(HD2ARCHIVE hArchive)
{
	sgtDataTables.ptTreasureClassIndex = ExcelIndexCreate();
	MonsterTblsAddItemTreasureClasses();
	MonsterTblsLoadTreasureClassEx(hArchive);
	MonsterTblsFindChestTreasureClasses();
}

static WORD __fastcall MonsterTblsReadNumber(const char *psz)
{
	return (WORD)atoi(psz);
}

static WORD __fastcall MonsterTblsNextNumber(char **ppszArgs)
{
	char *pszValue;

	pszValue = *ppszArgs;
	*ppszArgs = strchr(pszValue, ',');
	if (*ppszArgs)
		*(*ppszArgs)++ = 0;
	return MonsterTblsReadNumber(pszValue);
}

static void __fastcall MonsterTblsLoadTreasureClassRow(PTTREASURECLASSTXT ptTxt, int i)
{
	char szName[64];
	char szCode[4];
	PTTREASURECLASSREC ptTC;
	PTTREASURECLASSNODE ptNode;
	UNIQUEITEMMODSDATATBLDESC *ptUniques;
	SETITEMMODSDATATBLDESC *ptSets;
	PTITEMSTXT ptItem;
	char *pszItem;
	char *pszArgs;
	char *pszArg;
	char *psz;
	BOOL bFound;
	int nIndex;
	int nProb;
	int nItem;
	int j;
	int k;
	int n;

	ptTC = MonsterTblsAddTreasureClass(ptTxt[i].treasure_class);
	if (ptTC == NULL)
		return;
	ptTC->nPicks = ptTxt[i].picks;
	if (ptTC->nPicks == 0)
		ptTC->nPicks = 1;
	ptTC->nNoDrop = ptTxt[i].nodrop;
	j = 0;
	do
	{
		ptTC->awQuality[j] = (&ptTxt[i].magic)[j];
		j++;
	} while (j < 6);
	for (j = 0; j < 10; j++)
	{
		if (!ptTxt[i].item[j][0])
			break;
		bFound = FALSE;
		ptNode = NULL;
		if (ptTxt[i].prob[j] > 0)
		{
			nProb = ptTxt[i].prob[j];
			pszItem = ptTxt[i].item[j];
			if (*pszItem == '"')
				pszItem++;
			for (psz = pszItem; *psz; psz++)
			{
				if (*psz == '"')
					*psz = 0;
			}
			pszArgs = strchr(pszItem, ',');
			if (pszArgs)
				*pszArgs++ = 0;
			ptItem = NULL;
			if (strlen(pszItem) <= 4)
			{
				szCode[0] = pszItem[0] ? pszItem[0] : ' ';
				szCode[1] = pszItem[1] ? pszItem[1] : ' ';
				szCode[2] = pszItem[2] ? pszItem[2] : ' ';
				szCode[3] = pszItem[3] ? pszItem[3] : ' ';
				ptItem = ItemTblsFindItemByCode(*(DWORD *)szCode, &nItem);
			}
			if (ptItem)
			{
				ptNode = MonsterTblsAddTreasureClassNode(ptTC);
				ptNode->nIndex = nItem;
				if (ptItem->version >= 100)
					ptNode->bFlags = ptNode->bFlags | TCNODE_EXPANSION;
				MonsterTblsSetTreasureClassProb(ptTC, ptNode, nProb, ptItem->version >= 100);
			}
			else
			{
				nIndex = ExcelIndexGetIndexFromStr(sgtDataTables.ptTreasureClassIndex, pszItem, 0);
				if (nIndex > 0)
				{
					ptNode = MonsterTblsAddTreasureClassNode(ptTC);
					ptNode->nIndex = nIndex;
					ptNode->bFlags = ptNode->bFlags | TCNODE_TREASURECLASS;
					if (sgtDataTables.ptTreasureClasses[nIndex].nClassicTotal == 0)
						ptNode->bFlags = ptNode->bFlags | TCNODE_EXPANSION;
					MonsterTblsSetTreasureClassProb(ptTC, ptNode, nProb, sgtDataTables.ptTreasureClasses[nIndex].nClassicTotal == 0);
				}
				else
				{
					ptUniques = ItemTblsGetUniqueItemDesc();
					for (k = 0; k < ptUniques->nSize; k++)
					{
						if (!_strnicmp(ptUniques->ptItemMods[k].name, pszItem, 32))
						{
							ptNode = MonsterTblsAddTreasureClassNode(ptTC);
							ItemTblsFindItemByCode(ptUniques->ptItemMods[k].code, &nItem);
							ptNode->nIndex = nItem;
							ptNode->wSpecial = (WORD)k;
							ptNode->bFlags = ptNode->bFlags | TCNODE_UNIQUE | TCNODE_EXPANSION;
							MonsterTblsSetTreasureClassProb(ptTC, ptNode, nProb, TRUE);
							bFound = TRUE;
						}
					}
					if (!bFound)
					{
						ptSets = ItemTblsGetSetItemDesc();
						for (k = 0; k < ptSets->nSize; k++)
						{
							for (n = 0; n < 6; n++)
							{
								SStrCopy(szName, ptSets->ptItemMods[k].items[n].itemsuffix, sizeof(szName));
								if (!_strnicmp(szName, pszItem, 32))
								{
									ptNode = MonsterTblsAddTreasureClassNode(ptTC);
									ItemTblsFindItemByCode(ptSets->ptItemMods[k].items[n].item, &nItem);
									ptNode->nIndex = nItem;
									ptNode->wSpecial = (WORD)k;
									ptNode->bFlags = ptNode->bFlags | TCNODE_SET | TCNODE_EXPANSION;
									MonsterTblsSetTreasureClassProb(ptTC, ptNode, nProb, TRUE);
									bFound = TRUE;
								}
							}
						}
						if (!bFound)
							continue;
					}
				}
			}
			if (ptNode == NULL)
				continue;
			while (pszArgs)
			{
				pszArg = pszArgs;
				pszArgs = strchr(pszArg, '=');
				if (pszArgs)
					*pszArgs++ = 0;
				if (pszArgs == NULL)
					break;
				if (!strcmp(pszArg, "mul"))
				{
					ptNode->wSpecial = MonsterTblsNextNumber(&pszArgs);
				}
				else if (!strcmp(pszArg, "cu"))
				{
					ptNode->awQuality[3] = MonsterTblsNextNumber(&pszArgs);
				}
				else if (!strcmp(pszArg, "cs"))
				{
					ptNode->awQuality[2] = MonsterTblsNextNumber(&pszArgs);
				}
				else if (!strcmp(pszArg, "cr"))
				{
					ptNode->awQuality[1] = MonsterTblsNextNumber(&pszArgs);
				}
				else if (!strcmp(pszArg, "cm"))
				{
					ptNode->awQuality[0] = MonsterTblsNextNumber(&pszArgs);
				}
				else if (!strcmp(pszArg, "ce"))
				{
					ptNode->awQuality[4] = MonsterTblsNextNumber(&pszArgs);
				}
				else if (!strcmp(pszArg, "cg"))
				{
					ptNode->awQuality[5] = MonsterTblsNextNumber(&pszArgs);
				}
				else
					break;
			}
		}
	}
}

static void __fastcall MonsterTblsLoadTreasureClassEx(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "treasure class", EXCEL_TYPE_STRING, 32, offsetof(TREASURECLASSTXT, treasure_class), NULL },
		{ "picks", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, picks), NULL },
		{ "unique", EXCEL_TYPE_WORD, 0, offsetof(TREASURECLASSTXT, unique), NULL },
		{ "set", EXCEL_TYPE_WORD, 0, offsetof(TREASURECLASSTXT, set), NULL },
		{ "rare", EXCEL_TYPE_WORD, 0, offsetof(TREASURECLASSTXT, rare), NULL },
		{ "magic", EXCEL_TYPE_WORD, 0, offsetof(TREASURECLASSTXT, magic), NULL },
		{ "nodrop", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, nodrop), NULL },
		{ "item1", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[0]), NULL },
		{ "prob1", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[0]), NULL },
		{ "item2", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[1]), NULL },
		{ "prob2", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[1]), NULL },
		{ "item3", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[2]), NULL },
		{ "prob3", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[2]), NULL },
		{ "item4", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[3]), NULL },
		{ "prob4", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[3]), NULL },
		{ "item5", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[4]), NULL },
		{ "prob5", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[4]), NULL },
		{ "item6", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[5]), NULL },
		{ "prob6", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[5]), NULL },
		{ "item7", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[6]), NULL },
		{ "prob7", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[6]), NULL },
		{ "item8", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[7]), NULL },
		{ "prob8", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[7]), NULL },
		{ "item9", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[8]), NULL },
		{ "prob9", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[8]), NULL },
		{ "item10", EXCEL_TYPE_STRING, 64, offsetof(TREASURECLASSTXT, item[9]), NULL },
		{ "prob10", EXCEL_TYPE_DWORD, 0, offsetof(TREASURECLASSTXT, prob[9]), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	PTTREASURECLASSTXT ptTxt;
	int nRows;
	int i;

	ptTxt = (PTTREASURECLASSTXT)DataTblsAllocAndTokenize(hArchive, "treasureclassex", tDesc, &nRows, sizeof(TREASURECLASSTXT));
	for (i = 0; i < nRows; i++)
	{
		if (!ptTxt[i].treasure_class[0])
			break;
		MonsterTblsLoadTreasureClassRow(ptTxt, i);
	}
	DataTblsFreeBlock(ptTxt);
}

void __fastcall MonsterTblsFreeTreasureClass(void)
{
	int i;

	ExcelIndexFree(sgtDataTables.ptTreasureClassIndex);
	for (i = 0; i < sgtDataTables.nTreasureClassExTbl; i++)
	{
		if (sgtDataTables.ptTreasureClasses[i].ptEntries)
		{
#line 1318
			D2FREEPOOL(NULL, sgtDataTables.ptTreasureClasses[i].ptEntries);
		}
	}
#line 1321
	D2FREEPOOL(NULL, sgtDataTables.ptTreasureClasses);
	sgtDataTables.ptTreasureClasses = NULL;
	sgtDataTables.nTreasureClassExTbl = 0;
}

void *__fastcall MonsterTblsGetTreasureClassDesc(void)
{
#line 1446
	ErrorManagerWarn("should never call this function in expansion", D2_THIS_FILE, __LINE__);
	return NULL;
}

void *__stdcall MonsterTblsGetTreasureClass(int nIndex)
{
#line 1458
	ErrorManagerWarn("should never call this function in expansion", D2_THIS_FILE, __LINE__);
	return NULL;
}

PTMONITEMPERCENTTXT __fastcall MonsterTblsLoadMonItemPercent(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"HeartPercent", EXCEL_TYPE_BYTE, 0, offsetof(MONITEMPERCENTTXT, HeartPercent), NULL},
			{"BodyPartPercent", EXCEL_TYPE_BYTE, 0, offsetof(MONITEMPERCENTTXT, BodyPartPercent), NULL},
			{"TreasureClassPercent", EXCEL_TYPE_BYTE, 0, offsetof(MONITEMPERCENTTXT, TreasureClassPercent), NULL},
			{"ComponentPercent", EXCEL_TYPE_BYTE, 0, offsetof(MONITEMPERCENTTXT, ComponentPercent), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	sgtMonItemPercentDataTblDesc.ptPercent = (PTMONITEMPERCENTTXT)DataTblsAllocAndTokenize(hArchive, "monitempercent", tDesc, &sgtMonItemPercentDataTblDesc.nSize, sizeof(MONITEMPERCENTTXT));
	return sgtMonItemPercentDataTblDesc.ptPercent;
}

void __fastcall MonsterTblsFreeMonItemPercent(void)
{
	DataTblsFreeBlock(sgtMonItemPercentDataTblDesc.ptPercent);
}

MONITEMPERCENTDATATBLDESC *__fastcall MonsterTblsGetMonItemPercentDesc(void)
{
	return &sgtMonItemPercentDataTblDesc;
}

PTMONITEMPERCENTTXT __stdcall MonsterTblsGetMonItemPercent(int nIndex)
{
	if (nIndex < sgtMonItemPercentDataTblDesc.nSize && nIndex != -1)
	{
#line 1517
		D2ASSERT(sgtMonItemPercentDataTblDesc.ptPercent);
#line 1518
		D2ASSERT((sgtMonItemPercentDataTblDesc.ptPercent + nIndex));
		return sgtMonItemPercentDataTblDesc.ptPercent + nIndex;
	}
	return NULL;
}

void __fastcall MonsterTblsLoadSuperUniques(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{ "Name", EXCEL_TYPE_STRING, 59, offsetof(SUPERUNIQUESTXT, Name), NULL },
			{ "Class", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, Class), NULL },
			{ "Mod1", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, Mod1), NULL },
			{ "Mod2", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, Mod2), NULL },
			{ "Mod3", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, Mod3), NULL },
			{ "MinGrp", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, MinGrp), NULL },
			{ "MaxGrp", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, MaxGrp), NULL },
			{ "AutoPos", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, AutoPos), NULL },
			{ "EClass", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, EClass), NULL },
			{ "Stacks", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, Stacks), NULL },
			{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int nRows;
	int i;

	gptSuperUniquesTxt = (PTSUPERUNIQUESTXT)DataTblsAllocAndTokenize(hArchive, "superuniques", tDesc, &nRows, sizeof(SUPERUNIQUESTXT));
	gnSuperUniques = nRows;
	for (i = 0; i < nRows; i++)
	{
		memset(gptSuperUniquesTxt[i].wszName, 0, 60);
		(void)D2LangUnicodestrncpy(gptSuperUniquesTxt[i].wszName, StrGetStringByKey(gptSuperUniquesTxt[i].Name), 60);
	}
	for (i = 0; i <= nRows; i++)
	{
		if (gptSuperUniquesTxt[i].EClass)
			gptSuperUniquesTxt[i].Class += 436;
	}
}

PTSUPERUNIQUESTXT __stdcall MonsterTblsGetSuperUnique(int nIndex)
{
	if (nIndex >= gnSuperUniques)
		return NULL;
	return &gptSuperUniquesTxt[nIndex];
}

BOOL __stdcall MonsterTblsTestSecondIsSel(PTUNIT hMonster)
{
#line 1579
	D2ASSERT(UnitGetType (hMonster) == UNIT_MONSTER);
	return MonsterTblsGetStats(hMonster->dwClassId)->IsSel2 != 0;
}

BOOL __stdcall MonsterTblsTestNeverSel(PTUNIT hMonster)
{
#line 1590
	D2ASSERT(UnitGetType (hMonster) == UNIT_MONSTER);
	return MonsterTblsGetStats(hMonster->dwClassId)->NeverSel != 0;
}

void __fastcall MonsterTblsLoadHirelings(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "id", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, id), NULL },
		{ "class", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, Class), NULL },
		{ "act", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, act), NULL },
		{ "difficulty", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, difficulty), NULL },
		{ "seller", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, seller), NULL },
		{ "gold", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, gold), NULL },
		{ "level", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, level), NULL },
		{ "namefirst", EXCEL_TYPE_STRING, 60, offsetof(HIRELINGTXT, namefirst), NULL },
		{ "namelast", EXCEL_TYPE_STRING, 60, offsetof(HIRELINGTXT, namelast), NULL },
		{ "exp/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, exp_lvl), NULL },
		{ "hp", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, hp), NULL },
		{ "hp/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, hp_lvl), NULL },
		{ "defense", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, defense), NULL },
		{ "def/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, def_lvl), NULL },
		{ "str", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, str), NULL },
		{ "str/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, str_lvl), NULL },
		{ "dex", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, dex), NULL },
		{ "dex/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, dex_lvl), NULL },
		{ "ar", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, ar), NULL },
		{ "ar/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, ar_lvl), NULL },
		{ "share", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, share), NULL },
		{ "dmg-min", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, dmg_min), NULL },
		{ "dmg-max", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, dmg_max), NULL },
		{ "dmg/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, dmg_lvl), NULL },
		{ "resist", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, resist), NULL },
		{ "resist/lvl", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, resist_lvl), NULL },
		{ "hiredesc", EXCEL_TYPE_CODETOBYTE, 0, offsetof(HIRELINGTXT, hiredesc), &sgtDataTables.ptHireDescIndex },
		{ "defaultchance", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, defaultchance), NULL },
		{ "skill1", EXCEL_TYPE_NAMETODWORD, 0, offsetof(HIRELINGTXT, skill[0]), &sgtDataTables.ptSkillsIndex },
		{ "mode1", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, mode[0]), NULL },
		{ "chance1", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chance[0]), NULL },
		{ "chanceperlvl1", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chanceperlvl[0]), NULL },
		{ "level1", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, skilllevel[0]), NULL },
		{ "lvlperlvl1", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, lvlperlvl[0]), NULL },
		{ "skill2", EXCEL_TYPE_NAMETODWORD, 0, offsetof(HIRELINGTXT, skill[1]), &sgtDataTables.ptSkillsIndex },
		{ "mode2", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, mode[1]), NULL },
		{ "chance2", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chance[1]), NULL },
		{ "chanceperlvl2", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chanceperlvl[1]), NULL },
		{ "level2", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, skilllevel[1]), NULL },
		{ "lvlperlvl2", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, lvlperlvl[1]), NULL },
		{ "skill3", EXCEL_TYPE_NAMETODWORD, 0, offsetof(HIRELINGTXT, skill[2]), &sgtDataTables.ptSkillsIndex },
		{ "mode3", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, mode[2]), NULL },
		{ "chance3", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chance[2]), NULL },
		{ "chanceperlvl3", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chanceperlvl[2]), NULL },
		{ "level3", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, skilllevel[2]), NULL },
		{ "lvlperlvl3", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, lvlperlvl[2]), NULL },
		{ "skill4", EXCEL_TYPE_NAMETODWORD, 0, offsetof(HIRELINGTXT, skill[3]), &sgtDataTables.ptSkillsIndex },
		{ "mode4", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, mode[3]), NULL },
		{ "chance4", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chance[3]), NULL },
		{ "chanceperlvl4", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chanceperlvl[3]), NULL },
		{ "level4", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, skilllevel[3]), NULL },
		{ "lvlperlvl4", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, lvlperlvl[3]), NULL },
		{ "skill5", EXCEL_TYPE_NAMETODWORD, 0, offsetof(HIRELINGTXT, skill[4]), &sgtDataTables.ptSkillsIndex },
		{ "mode5", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, mode[4]), NULL },
		{ "chance5", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chance[4]), NULL },
		{ "chanceperlvl5", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chanceperlvl[4]), NULL },
		{ "level5", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, skilllevel[4]), NULL },
		{ "lvlperlvl5", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, lvlperlvl[4]), NULL },
		{ "skill6", EXCEL_TYPE_NAMETODWORD, 0, offsetof(HIRELINGTXT, skill[5]), &sgtDataTables.ptSkillsIndex },
		{ "mode6", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, mode[5]), NULL },
		{ "chance6", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chance[5]), NULL },
		{ "chanceperlvl6", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, chanceperlvl[5]), NULL },
		{ "level6", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, skilllevel[5]), NULL },
		{ "lvlperlvl6", EXCEL_TYPE_BYTE, 0, offsetof(HIRELINGTXT, lvlperlvl[5]), NULL },
		{ "head", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, head), NULL },
		{ "torso", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, torso), NULL },
		{ "weapon", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, weapon), NULL },
		{ "shield", EXCEL_TYPE_DWORD, 0, offsetof(HIRELINGTXT, shield), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	void *pString;
	int i;
	BOOL fExpansion;

	sgtDataTables.ptHirelingStats = (PTHIRELINGTXT)DataTblsAllocAndTokenize(hArchive, "hireling", tDesc, &sgtDataTables.nNumHirelings, sizeof(HIRELINGTXT));
	fExpansion = FogIsExpansion();
	for (i = 0; i < sgtDataTables.nNumHirelings; i++)
	{
		pString = NULL;
		sgtDataTables.ptHirelingStats[i].wNameFirst = StrGetStringIdByKey(sgtDataTables.ptHirelingStats[i].namefirst, &pString);
		sgtDataTables.ptHirelingStats[i].wNameLast = StrGetStringIdByKey(sgtDataTables.ptHirelingStats[i].namelast, &pString);
		if (fExpansion)
		{
#line 1692
			D2ASSERT(sgtDataTables.ptHirelingStats[i].wNameFirst > 0);
#line 1693
			D2ASSERT(sgtDataTables.ptHirelingStats[i].wNameLast > sgtDataTables.ptHirelingStats[i].wNameFirst);
		}
	}
}

void __fastcall MonsterTblsFreeHirelings(void)
{
	DataTblsFreeBlock(sgtDataTables.ptHirelingStats);
}

PTHIRELINGTXT __stdcall MonsterTblsGetHireling(int nId, int nLevel)
{
	PTHIRELINGTXT ptFound;
	PTHIRELINGTXT ptHireling;
	int i;

	ptFound = NULL;
	for (i = 0; i < sgtDataTables.nNumHirelings; i++)
	{
		ptHireling = &sgtDataTables.ptHirelingStats[i];
		if (ptHireling->id == nId)
		{
			if (ptFound == NULL)
				ptFound = ptHireling;
			else
			{
				if (ptHireling->level > nLevel)
					break;
				ptFound = ptHireling;
			}
		}
		else if (ptHireling->id > nId)
			break;
	}
	return ptFound;
}

PTHIRELINGTXT __stdcall MonsterTblsFindHirelingByName(WORD wName, PTHIRELINGTXT ptPrev)
{
	PTHIRELINGTXT ptHireling;
	int nStart;
	int i;

	ptHireling = NULL;
	nStart = 0;
	if (ptPrev)
		nStart = ptPrev - sgtDataTables.ptHirelingStats + 1;
	for (i = nStart; i < sgtDataTables.nNumHirelings; i++)
	{
		if (sgtDataTables.ptHirelingStats[i].wNameFirst <= wName && sgtDataTables.ptHirelingStats[i].wNameLast >= wName)
		{
			ptHireling = &sgtDataTables.ptHirelingStats[i];
			break;
		}
	}
	return ptHireling;
}

PTHIRELINGTXT __stdcall MonsterTblsFindHirelingByClass(int nClass, PTHIRELINGTXT ptPrev)
{
	PTHIRELINGTXT ptHireling;
	int nStart;
	int i;

	ptHireling = NULL;
	nStart = 0;
	if (ptPrev)
		nStart = ptPrev - sgtDataTables.ptHirelingStats + 1;
	for (i = nStart; i < sgtDataTables.nNumHirelings; i++)
	{
		if (sgtDataTables.ptHirelingStats[i].Class == nClass)
		{
			ptHireling = &sgtDataTables.ptHirelingStats[i];
			break;
		}
	}
	return ptHireling;
}

PTHIRELINGTXT __stdcall MonsterTblsFindHirelingBySeller(int nSeller, int nDifficulty, PTHIRELINGTXT ptPrev)
{
	PTHIRELINGTXT ptHireling;
	int nStart;
	int i;

	ptHireling = NULL;
	nStart = 0;
	if (ptPrev)
		nStart = ptPrev - sgtDataTables.ptHirelingStats + 1;
	nDifficulty++;
	for (i = nStart; i < sgtDataTables.nNumHirelings; i++)
	{
		if (sgtDataTables.ptHirelingStats[i].seller == nSeller && sgtDataTables.ptHirelingStats[i].difficulty == nDifficulty)
		{
			ptHireling = &sgtDataTables.ptHirelingStats[i];
			break;
		}
	}
	return ptHireling;
}

PTHIRELINGTXT __stdcall MonsterTblsFindNextHireling(int nAct, int nDifficulty, PTHIRELINGTXT ptPrev)
{
	PTHIRELINGTXT ptHireling;
	int nLevel;
	int nStart;
	int i;

	nAct++;
	nDifficulty++;
	nStart = 0;
	nLevel = 0;
	if (ptPrev)
	{
		nStart = ptPrev - sgtDataTables.ptHirelingStats + 1;
		nLevel = ptPrev->level;
	}
	for (i = nStart; i < sgtDataTables.nNumHirelings; i++)
	{
		ptHireling = &sgtDataTables.ptHirelingStats[i];
		if (ptHireling->act == nAct && ptHireling->difficulty == nDifficulty && (nLevel == 0 || ptHireling->level == nLevel))
			return ptHireling;
		if (ptHireling->act > nAct && ptHireling->difficulty > nDifficulty)
			break;
	}
	return NULL;
}

void __fastcall MonsterTblsLoadNpcs(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
	{
		{ "npc", EXCEL_TYPE_STRING, 59, offsetof(NPCTXT, npc), NULL },
		{ "sell mult", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, sell_mult), NULL },
		{ "buy mult", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, buy_mult), NULL },
		{ "rep mult", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, rep_mult), NULL },
		{ "questflag A", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questflag[0]), NULL },
		{ "questflag B", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questflag[1]), NULL },
		{ "questflag C", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questflag[2]), NULL },
		{ "questsellmult A", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questsellmult[0]), NULL },
		{ "questsellmult B", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questsellmult[1]), NULL },
		{ "questsellmult C", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questsellmult[2]), NULL },
		{ "questbuymult A", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questbuymult[0]), NULL },
		{ "questbuymult B", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questbuymult[1]), NULL },
		{ "questbuymult C", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questbuymult[2]), NULL },
		{ "questrepmult A", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questrepmult[0]), NULL },
		{ "questrepmult B", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questrepmult[1]), NULL },
		{ "questrepmult C", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, questrepmult[2]), NULL },
		{ "max buy", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, max_buy[0]), NULL },
		{ "max buy (N)", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, max_buy[1]), NULL },
		{ "max buy (H)", EXCEL_TYPE_DWORD, 0, offsetof(NPCTXT, max_buy[2]), NULL },
		{ "end", EXCEL_TYPE_END, 0, 0, NULL },
	};
	int i;
	int j;
	char *pszClass;

	sgtDataTables.ptNpcTxt = (PTNPCTXT)DataTblsAllocAndTokenize(hArchive, "npc", tDesc, &sgtDataTables.nNumNpcs, sizeof(NPCTXT));
	for (i = 0; i < sgtDataTables.nNumNpcs; i++)
	{
		for (j = 0; j < sgnMonsterInitStats; j++)
		{
			pszClass = sgptMonsterInitStats[j].Class;
			if (!_strnicmp(sgtDataTables.ptNpcTxt[i].npc, pszClass, 60))
			{
				sgtDataTables.ptNpcTxt[i].nClassId = j;
				break;
			}
		}
	}
}

void __fastcall MonsterTblsFreeNpcs(void)
{
	DataTblsFreeBlock(sgtDataTables.ptNpcTxt);
}

PTNPCTXT __stdcall MonsterTblsGetNpc(int nClass)
{
	PTNPCTXT ptNpc;
	int i;

	for (i = 0; i < sgtDataTables.nNumNpcs; i++)
	{
		ptNpc = &sgtDataTables.ptNpcTxt[i];
		if (ptNpc->nClassId == nClass)
			return ptNpc;
	}
	return NULL;
}
