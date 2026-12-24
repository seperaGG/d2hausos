#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Common\\DATATBLS\\MonsterTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>

struct TREASURECLASSDATATBLDESC
{
	int nSize;
	PTTREASURECLASSTXT ptTreasureClass;
};
typedef struct TREASURECLASSDATATBLDESC TREASURECLASSDATATBLDESC;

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
PTSUPERUNIQUESTXT gptSuperUniquesTxt = NULL;
static TREASURECLASSDATATBLDESC sgtTreasureClassDataTblDesc = {0};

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
	DWORD dwVelocity;
	DWORD dwToken;
	int i;

#line 51
	D2ASSERT(sgptMonsterInitStats);
#line 53
	D2ASSERT(nSize == NUM_MONSTERCLASS);
	dwSpeed = 0;
	dwLastToken = 0;
	dwVelocity = 0;
	for (i = 0; i < NUM_MONSTERCLASS; i++)
	{
		dwToken = (TokTblsGetMonsterToken(i, 0))->token;
		if (dwToken != dwLastToken)
		{
			dwLastToken = dwToken;
			dwSpeed = AnimTblsFindSequence(0, (DWORD)i, 2, 1, 0)->dwSpeed;
			sgptMonsterInitStats[i].nWalkAnimRate = (int)dwSpeed;
			dwVelocity = (DWORD)sgptMonsterInitStats[i].nVelocity;
		}
		else if (dwVelocity)
			sgptMonsterInitStats[i].nWalkAnimRate =
				(int)((DWORD)sgptMonsterInitStats[i].nVelocity * dwSpeed / dwVelocity);
		else
			sgptMonsterInitStats[i].nWalkAnimRate = (int)dwSpeed;
	}
}

void __fastcall MonsterTblsLoadMonStats(HD2ARCHIVE hArchive)
{
	PTMONSTATS ptCrawl;
	EXCELCOLDESC tDesc[] =
		{
			{"Class", EXCEL_TYPE_STRING, 59, offsetof(MONSTATS, Class), NULL},
			{"Descriptor", EXCEL_TYPE_STRING, 59, offsetof(MONSTATS, Descriptor), NULL},
			{"BaseId", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, nBaseId), NULL},
			{"Spawned", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Spawned), NULL},
			{"Code", EXCEL_TYPE_STRING, 4, offsetof(MONSTATS, Code), NULL},
			{"NoMap", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, NoMap), NULL},
			{"SizeX", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, dwSizeX), NULL},
			{"SizeY", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, SizeY), NULL},
			{"Height", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Height), NULL},
			{"OverlayHeight", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, OverlayHeight), NULL},
			{"Velocity", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, nVelocity), NULL},
			{"Run", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Run), NULL},
			{"Level", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Level[0]), NULL},
			{"Level(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Level[1]), NULL},
			{"Level(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Level[2]), NULL},
			{"MeleeRng", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bMeleeRng), NULL},
			{"Rarity", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Rarity), NULL},
			{"MinGrp", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bMinGrp), NULL},
			{"MaxGrp", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bMaxGrp), NULL},
			{"HD", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, HD), NULL},
			{"TR", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TR), NULL},
			{"LG", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LG), NULL},
			{"RA", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, RA), NULL},
			{"LA", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LA), NULL},
			{"RH", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, RH), NULL},
			{"LH", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LH), NULL},
			{"SH", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SH), NULL},
			{"S1", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[0]), NULL},
			{"S2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[1]), NULL},
			{"S3", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[2]), NULL},
			{"S4", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[3]), NULL},
			{"S5", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[4]), NULL},
			{"S6", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[5]), NULL},
			{"S7", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[6]), NULL},
			{"S8", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S[7]), NULL},
			{"TotalPieces", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TotalPieces), NULL},
			{"BaseW", EXCEL_TYPE_CODE, 0, offsetof(MONSTATS, BaseW), NULL},
			{"AIParam1", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, AIParam[0]), NULL},
			{"AIParam2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, AIParam[1]), NULL},
			{"AIParam3", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, AIParam[2]), NULL},
			{"AIParam4", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, AIParam[3]), NULL},
			{"AIParam5", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, AIParam[4]), NULL},
			{"ModeDH", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeDH), NULL},
			{"ModeN", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeN), NULL},
			{"ModeW", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeW), NULL},
			{"ModeGH", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeGH), NULL},
			{"ModeA1", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeA1), NULL},
			{"ModeA2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeA2), NULL},
			{"ModeB", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeB), NULL},
			{"ModeC", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeC), NULL},
			{"ModeS1", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeS1), NULL},
			{"ModeS2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeS2), NULL},
			{"ModeS3", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeS3), NULL},
			{"ModeS4", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeS4), NULL},
			{"ModeDD", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeDD), NULL},
			{"ModeKB", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeKB), NULL},
			{"ModeSQ", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ModeSQ), NULL},
			{"ModeRN", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bModeRN), NULL},
			{"ElMode", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ElMode), NULL},
			{"ElType", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ElType), NULL},
			{"ElPct", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ElPct), NULL},
			{"ElMinD", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ElMinD), NULL},
			{"ElMaxD", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ElMaxD), NULL},
			{"ElDur", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ElDur), NULL},
			{"MissA1", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissA1), NULL},
			{"MissA2", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissA2), NULL},
			{"MissS1", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, dwMissS1), NULL},
			{"MissS2", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissS2), NULL},
			{"MissS3", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissS3), NULL},
			{"MissS4", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissS4), NULL},
			{"MissC", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissC), NULL},
			{"MissSQ", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MissSQ), NULL},
			{"A1Move", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, A1Move), NULL},
			{"A2Move", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, A2Move), NULL},
			{"S1Move", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S1Move), NULL},
			{"S2Move", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S2Move), NULL},
			{"S3Move", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S3Move), NULL},
			{"S4Move", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, S4Move), NULL},
			{"CMove", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bCMove), NULL},
			{"Align", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bAlign), NULL},
			{"IsMelee", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bIsMelee), NULL},
			{"IsSel", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, IsSel), NULL},
			{"IsSel2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, IsSel2), NULL},
			{"NeverSel", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, NeverSel), NULL},
			{"CorpseSel", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, CorpseSel), NULL},
			{"IsAtt", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bIsAtt), NULL},
			{"IsNPC", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bIsNPC), NULL},
			{"IsCritter", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bIsCritter), NULL},
			{"InTown", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bInTown), NULL},
			{"Bleed", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Bleed), NULL},
			{"Shadow", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Shadow), NULL},
			{"Light", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Light), NULL},
			{"NoUniqueShift", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, NoUniqueShift), NULL},
			{"CompositeDeath", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, CompositeDeath), NULL},
			{"Skill1", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Skill1), NULL},
			{"Skill1Seq", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill1Seq), NULL},
			{"Skill1Lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill1Lvl), NULL},
			{"Skill2", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Skill2), NULL},
			{"Skill2Seq", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill2Seq), NULL},
			{"Skill2Lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill2Lvl), NULL},
			{"Skill3", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Skill3), NULL},
			{"Skill3Seq", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill3Seq), NULL},
			{"Skill3Lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill3Lvl), NULL},
			{"Skill4", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Skill4), NULL},
			{"Skill4Seq", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill4Seq), NULL},
			{"Skill4Lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill4Lvl), NULL},
			{"Skill5", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Skill5), NULL},
			{"Skill5Seq", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill5Seq), NULL},
			{"Skill5Lvl", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, Skill5Lvl), NULL},
			{"LightR", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LightR), NULL},
			{"LightG", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LightG), NULL},
			{"LightB", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LightB), NULL},
			{"DamageResist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, DamageResist[0]), NULL},
			{"DamageResist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, DamageResist[1]), NULL},
			{"DamageResist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, DamageResist[2]), NULL},
			{"MagicResist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, MagicResist[0]), NULL},
			{"MagicResist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, MagicResist[1]), NULL},
			{"MagicResist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, MagicResist[2]), NULL},
			{"FireResist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, FireResist[0]), NULL},
			{"FireResist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, FireResist[1]), NULL},
			{"FireResist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, FireResist[2]), NULL},
			{"LightResist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LightResist[0]), NULL},
			{"LightResist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LightResist[1]), NULL},
			{"LightResist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, LightResist[2]), NULL},
			{"ColdResist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ColdResist[0]), NULL},
			{"ColdResist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ColdResist[1]), NULL},
			{"ColdResist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, ColdResist[2]), NULL},
			{"PoisonResist", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, PoisonResist[0]), NULL},
			{"PoisonResist(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, PoisonResist[1]), NULL},
			{"PoisonResist(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, PoisonResist[2]), NULL},
			{"DamageRegen", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, nDamageRegen), NULL},
			{"eLUndead", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bLUndead), NULL},
			{"eHUndead", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bHUndead), NULL},
			{"eDemon", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, eDemon), NULL},
			{"eMagicUsing", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, eMagicUsing), NULL},
			{"eLarge", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, eLarge), NULL},
			{"eSmall", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, eSmall), NULL},
			{"eFlying", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bFlying), NULL},
			{"eOpenDoors", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bOpenDoors), NULL},
			{"eBoss", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, eBoss), NULL},
			{"eSpawnCol", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bSpawnCol), NULL},
			{"PixHeight", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, PixHeight), NULL},
			{"Interact", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bInteract), NULL},
			{"MinHP", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, anMinHP[0]), NULL},
			{"MinHP(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, anMinHP[1]), NULL},
			{"MinHP(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, anMinHP[2]), NULL},
			{"MaxHP", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MaxHP[0]), NULL},
			{"MaxHP(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MaxHP[1]), NULL},
			{"MaxHP(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, MaxHP[2]), NULL},
			{"AC", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, AC[0]), NULL},
			{"AC(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, AC[1]), NULL},
			{"AC(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, AC[2]), NULL},
			{"Exp", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Exp[0]), NULL},
			{"Exp(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Exp[1]), NULL},
			{"Exp(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, Exp[2]), NULL},
			{"ToBlock", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bToBlock), NULL},
			{"A1MinD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, pnAttack1MinDamage[0]), NULL},
			{"A1MinD(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, pnAttack1MinDamage[1]), NULL},
			{"A1MinD(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, pnAttack1MinDamage[2]), NULL},
			{"A1MaxD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, pnAttack1MaxDamage[0]), NULL},
			{"A1MaxD(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, pnAttack1MaxDamage[1]), NULL},
			{"A1MaxD(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, pnAttack1MaxDamage[2]), NULL},
			{"A1ToHit", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A1ToHit[0]), NULL},
			{"A1ToHit(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A1ToHit[1]), NULL},
			{"A1ToHit(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A1ToHit[2]), NULL},
			{"A2MinD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2MinD[0]), NULL},
			{"A2MinD(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2MinD[1]), NULL},
			{"A2MinD(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2MinD[2]), NULL},
			{"A2MaxD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2MaxD[0]), NULL},
			{"A2MaxD(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2MaxD[1]), NULL},
			{"A2MaxD(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2MaxD[2]), NULL},
			{"A2ToHit", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2ToHit[0]), NULL},
			{"A2ToHit(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2ToHit[1]), NULL},
			{"A2ToHit(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, A2ToHit[2]), NULL},
			{"S1MinD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1MinD[0]), NULL},
			{"S1MinD(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1MinD[1]), NULL},
			{"S1MinD(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1MinD[2]), NULL},
			{"S1MaxD", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1MaxD[0]), NULL},
			{"S1MaxD(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1MaxD[1]), NULL},
			{"S1MaxD(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1MaxD[2]), NULL},
			{"S1ToHit", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1ToHit[0]), NULL},
			{"S1ToHit(N)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1ToHit[1]), NULL},
			{"S1ToHit(H)", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, S1ToHit[2]), NULL},
			{"SpawnComponents", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bSpawnComponents), NULL},
			{"Soft", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bSoft), NULL},
			{"Heart", EXCEL_TYPE_CODE, 0, offsetof(MONSTATS, Heart), NULL},
			{"BodyPart", EXCEL_TYPE_CODE, 0, offsetof(MONSTATS, BodyPart), NULL},
			{"TreasureClass1", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TreasureClass[0][0]), NULL},
			{"TreasureClass2", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TreasureClass[0][1]), NULL},
			{"TreasureClass3", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TreasureClass[0][2]), NULL},
			{"TreasureClass4", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TreasureClass[0][3]), NULL},
			{"TreasureClass1(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TreasureClass[1][0]), NULL},
			{"TreasureClass2(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TreasureClass[1][1]), NULL},
			{"TreasureClass3(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TreasureClass[1][2]), NULL},
			{"TreasureClass4(N)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TreasureClass[1][3]), NULL},
			{"TreasureClass1(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TreasureClass[2][0]), NULL},
			{"TreasureClass2(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TreasureClass[2][1]), NULL},
			{"TreasureClass3(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TreasureClass[2][2]), NULL},
			{"TreasureClass4(H)", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, TreasureClass[2][3]), NULL},
			{"SpawnPctBonus", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bSpawnPctBonus), NULL},
			{"Killable", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bKillable), NULL},
			{"Switch", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bSwitch), NULL},
			{"Restore", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bRestore), NULL},
			{"NeverCount", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bNeverCount), NULL},
			{"HitClass", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, HitClass), NULL},
			{"SplEndDeath", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SplEndDeath), NULL},
			{"SplGetModeChart", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SplGetModeChart), NULL},
			{"SplEndGeneric", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SplEndGeneric), NULL},
			{"SplClientEnd", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, SplClientEnd), NULL},
			{"DeadCollision", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bDeadCollision), NULL},
			{"UnflatDead", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, UnflatDead), NULL},
			{"BloodLocal", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, BloodLocal), NULL},
			{"DeathDamage", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bDeathDamage), NULL},
			{"PetIgnore", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, bPetIgnore), NULL},
			{"NoGfxHitTest", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, NoGfxHitTest), NULL},
			{"HitTestTop", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, HitTestTop), NULL},
			{"HitTestLeft", EXCEL_TYPE_DWORD, 0, offsetof(MONSTATS, HitTestLeft), NULL},
			{"HitTestWidth", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, HitTestWidth), NULL},
			{"HitTestHeight", EXCEL_TYPE_BYTE, 0, offsetof(MONSTATS, HitTestHeight), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};
	int nSize;
	PTMONSTATSRUN ptRun;
	int nBaseId;
	int nCount;
	int i;
	DWORD j;
	int k;

	sgptMonsterInitStats = (PTMONSTATS)DataTblsAllocAndTokenize(hArchive, "monstats", tDesc, &nSize, sizeof(MONSTATS));
	for (i = 0; i < nSize; i++)
	{
		memset(sgptMonsterInitStats[i].awName, 0, 60);
		memset(sgptMonsterInitStats[i].awDescriptor, 0, 60);
		(void)D2LangUnicodestrncpy(sgptMonsterInitStats[i].awName, StrGetStringByKey(sgptMonsterInitStats[i].Class), 60);
		(void)D2LangUnicodestrncpy(sgptMonsterInitStats[i].awDescriptor, StrGetStringByKey(sgptMonsterInitStats[i].Descriptor), 60);
		sgptMonsterInitStats[i].Rarity++;
	}
	j = nSize;
#line 117
	ptRun = (PTMONSTATSRUN)D2ALLOCPOOL(NULL, nSize * sizeof(MONSTATSRUN));
	gptMonStatsRuns = ptRun;
	ptCrawl = sgptMonsterInitStats;
#line 122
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
#line 448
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
}

PTMONSTATS __stdcall MonsterTblsGetStats(int nClass)
{
#line 475
	D2ASSERT(sgptMonsterInitStats);
	return &sgptMonsterInitStats[nClass];
}

void __stdcall MonsterTblsSetVelocity(int nClass, int nVelocity)
{
#line 482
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

PTTREASURECLASSTXT __fastcall MonsterTblsLoadTreasureClass(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"NumCodes", EXCEL_TYPE_BYTE, 0, offsetof(TREASURECLASSTXT, NumCodes), NULL},
			{"Code1", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[0]), NULL},
			{"Code2", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[1]), NULL},
			{"Code3", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[2]), NULL},
			{"Code4", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[3]), NULL},
			{"Code5", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[4]), NULL},
			{"Code6", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[5]), NULL},
			{"Code7", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[6]), NULL},
			{"Code8", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[7]), NULL},
			{"Code9", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[8]), NULL},
			{"Code10", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[9]), NULL},
			{"Code11", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[10]), NULL},
			{"Code12", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[11]), NULL},
			{"Code13", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[12]), NULL},
			{"Code14", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[13]), NULL},
			{"Code15", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[14]), NULL},
			{"Code16", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[15]), NULL},
			{"Code17", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[16]), NULL},
			{"Code18", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[17]), NULL},
			{"Code19", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[18]), NULL},
			{"Code20", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[19]), NULL},
			{"Code21", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[20]), NULL},
			{"Code22", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[21]), NULL},
			{"Code23", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[22]), NULL},
			{"Code24", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[23]), NULL},
			{"Code25", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[24]), NULL},
			{"Code26", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[25]), NULL},
			{"Code27", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[26]), NULL},
			{"Code28", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[27]), NULL},
			{"Code29", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[28]), NULL},
			{"Code30", EXCEL_TYPE_CODE, 0, offsetof(TREASURECLASSTXT, Code[29]), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	sgtTreasureClassDataTblDesc.ptTreasureClass = (PTTREASURECLASSTXT)DataTblsAllocAndTokenize(hArchive, "treasureclass", tDesc, &sgtTreasureClassDataTblDesc.nSize, sizeof(TREASURECLASSTXT));
	return sgtTreasureClassDataTblDesc.ptTreasureClass;
}

void __fastcall MonsterTblsFreeTreasureClass(void)
{
	DataTblsFreeBlock(sgtTreasureClassDataTblDesc.ptTreasureClass);
}

TREASURECLASSDATATBLDESC *__fastcall MonsterTblsGetTreasureClassDesc(void)
{
	return &sgtTreasureClassDataTblDesc;
}

PTTREASURECLASSTXT __stdcall MonsterTblsGetTreasureClass(int nIndex)
{
	if (nIndex < sgtTreasureClassDataTblDesc.nSize && nIndex != -1)
	{
#line 697
		D2ASSERT(sgtTreasureClassDataTblDesc.ptTreasureClass);
#line 698
		D2ASSERT((sgtTreasureClassDataTblDesc.ptTreasureClass + nIndex));
		return sgtTreasureClassDataTblDesc.ptTreasureClass + nIndex;
	}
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
#line 749
		D2ASSERT(sgtMonItemPercentDataTblDesc.ptPercent);
#line 750
		D2ASSERT((sgtMonItemPercentDataTblDesc.ptPercent + nIndex));
		return sgtMonItemPercentDataTblDesc.ptPercent + nIndex;
	}
	return NULL;
}

void __fastcall MonsterTblsLoadSuperUniques(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"Name", EXCEL_TYPE_STRING, 59, offsetof(SUPERUNIQUESTXT, Name), NULL},
			{"Class", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, Class), NULL},
			{"Mod1", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, Mod1), NULL},
			{"Mod2", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, Mod2), NULL},
			{"Mod3", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, Mod3), NULL},
			{"MinGrp", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, MinGrp), NULL},
			{"MaxGrp", EXCEL_TYPE_DWORD, 0, offsetof(SUPERUNIQUESTXT, MaxGrp), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};
	int nRows;
	int i;

	gptSuperUniquesTxt = (PTSUPERUNIQUESTXT)DataTblsAllocAndTokenize(hArchive, "superuniques", tDesc, &nRows, sizeof(SUPERUNIQUESTXT));
	for (i = 0; i < nRows; i++)
	{
		memset(gptSuperUniquesTxt[i].wszName, 0, 60);
		(void)D2LangUnicodestrncpy(gptSuperUniquesTxt[i].wszName, StrGetStringByKey(gptSuperUniquesTxt[i].Name), 60);
	}
}

PTSUPERUNIQUESTXT __stdcall MonsterTblsGetSuperUnique(int nIndex)
{
	return &gptSuperUniquesTxt[nIndex];
}

BOOL __stdcall MonsterTblsTestSecondIsSel(PTUNIT hMonster)
{
#line 796
	D2ASSERT(UnitGetType (hMonster) == UNIT_MONSTER);
	return MonsterTblsGetStats(hMonster->dwClassId)->IsSel2 != 0;
}

BOOL __stdcall MonsterTblsTestNeverSel(PTUNIT hMonster)
{
#line 807
	D2ASSERT(UnitGetType (hMonster) == UNIT_MONSTER);
	return MonsterTblsGetStats(hMonster->dwClassId)->NeverSel != 0;
}
