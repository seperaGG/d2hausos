#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\GAME\\PalShift.cpp"
#include "D2Client.h"
#include "D2Macros.h"

PALSHIFTCLASS sgatShiftClass[575] = {0};
PALSHIFT *sgptShifts = 0;
DWORD sgdw1012fc14 = 0;
BYTE sgaabRandTransform[30][256] = {0};
BOOL sgfRandTransform = 0;
BYTE *sgptBlood = 0;
#define NUM_RANDTABLES 30

static inline int PalShiftCode(int nClass)
{
	MONSTATS *ptStats;
	int nCode;

	nCode = 0;
	ptStats = (MONSTATS *)MonsterTblsGetStats(nClass);
	if (ptStats)
		nCode = (ptStats->Code[1] << 8) + ptStats->Code[0];
	return nCode;
}

void __fastcall PalShiftInit(void)
{
	HANDLE hRandFile;
	HANDLE hBloodFile;
	BYTE *ptBlood;
	MONSTATS *ptStats;
	int nCode;
	int i;

	for (i = 0; i < 1150; i++)
		((DWORD *)sgatShiftClass)[i] = 0;
	for (i = 0; i < 575; i++)
	{
		nCode = 0;
		ptStats = (MONSTATS *)MonsterTblsGetStats(i);
		if (ptStats)
			nCode = (ptStats->Code[1] << 8) + ptStats->Code[0];
		sgatShiftClass[i].nCode = nCode;
	}
	sgptShifts = NULL;
	if (ArchiveOpenFile(NULL, "Data\\Global\\Monsters\\RandTransforms.dat", &hRandFile, TRUE))
	{
		ArchiveReadFile(NULL, hRandFile, sgaabRandTransform, 7680);
		ArchiveCloseFile(NULL, hRandFile);
		sgfRandTransform = TRUE;
	}
	if (ArchiveOpenFile(NULL, "Data\\Global\\Monsters\\GreenBlood.dat", &hBloodFile, TRUE))
	{
#line 80
		ptBlood = (BYTE *)D2ALLOC2(256);
#line 81
		D2ASSERT(ptBlood);
		for (i = 0; i < 64; i++)
			((DWORD *)ptBlood)[i] = 0;
		ArchiveReadFile(NULL, hBloodFile, ptBlood, 256);
		ArchiveCloseFile(NULL, hBloodFile);
		sgptBlood = ptBlood;
	}
}

void __fastcall PalShiftShutdown(void)
{
	PALSHIFT *ptShift;
	PALSHIFT *ptNext;
	int i;

	for (ptShift = sgptShifts; ptShift; ptShift = ptNext)
	{
		ptNext = ptShift->ptNext;
#line 133
		D2FREE2(ptShift);
	}
	sgptShifts = NULL;
	for (i = 0; i < 575; i++)
		sgatShiftClass[i].ptShift = NULL;
	if (sgptBlood)
	{
#line 145
		D2FREE2(sgptBlood);
		sgptBlood = NULL;
	}
}

void __fastcall PalShiftLoadClass(int nClass)
{
	char szPath[256];
	MONSTATS *ptStats;
	PALSHIFT *ptShift;
	PALSHIFT *ptOther;
	HANDLE hFile;
	BYTE *ptBlood;
	BYTE *pbShift;
	BYTE *pbAlt;
	BYTE bShift;
	int nCode;
	int i, k;

	ptStats = (MONSTATS *)MonsterTblsGetStats(nClass);
	nCode = PalShiftCode(nClass);
	for (ptOther = sgptShifts; ptOther; ptOther = ptOther->ptNext)
	{
		if (ptOther->nCode == nCode)
			break;
	}
	if (ptOther)
		return;
	strcpy(szPath, "Data\\Global\\Monsters\\");
	strcat(szPath, ptStats->Code);
	strcat(szPath, "\\Cof\\palshift.dat");
	if (!ArchiveOpenFile(NULL, szPath, &hFile, TRUE))
		return;
#line 233
	ptShift = (PALSHIFT *)D2ALLOC2(sizeof(PALSHIFT));
#line 234
	D2ASSERT(ptShift);
	for (i = 0; i < 1026; i++)
		((DWORD *)ptShift)[i] = 0;
	ArchiveReadFile(NULL, hFile, ptShift->aabShift, 2048);
	ArchiveCloseFile(NULL, hFile);
	ptBlood = sgptBlood;
	memcpy(ptShift->aabShiftAlt, ptShift->aabShift, 2048);
	if (((MONSTATS *)MonsterTblsGetStats(nClass))->BloodLocal == 2)
	{
		for (k = 0; k < 8; k++)
		{
			pbShift = ptShift->aabShift[k];
			pbAlt = ptShift->aabShiftAlt[k];
			for (i = 1; i < 256; i++)
			{
				bShift = pbShift[i];
				if (ptBlood[bShift])
					pbAlt[i] = ptBlood[bShift];
			}
		}
	}
	ptShift->nCode = PalShiftCode(nClass);
	ptShift->ptNext = sgptShifts;
	sgptShifts = ptShift;
	for (i = 0; i < 575; i++)
	{
		if (ptShift->nCode == PalShiftCode(i))
			sgatShiftClass[i].ptShift = ptShift;
	}
}

void __fastcall PalShiftReload(void)
{
	PALSHIFT *ptShift;
	PALSHIFT *ptNext;
	int i;

	for (ptShift = sgptShifts; ptShift; ptShift = ptNext)
	{
		ptNext = ptShift->ptNext;
#line 272
		D2FREE2(ptShift);
	}
	sgptShifts = NULL;
	for (i = 0; i < 575; i++)
		sgatShiftClass[i].ptShift = NULL;
	PalShiftLoadClass(363);
	PalShiftLoadClass(364);
	PalShiftLoadClass(420);
	PalShiftLoadClass(421);
}

BYTE *__fastcall PalShiftFindTable(UNIT *ptUnit)
{
	PALSHIFT *ptShift;
	int eTransform;

	if (ptUnit->eType != UNIT_MONSTER)
		return NULL;
	ptShift = sgatShiftClass[ptUnit->dwClassId].ptShift;
	if (!ptShift)
		return NULL;
	eTransform = (int)UnitGetShift(ptUnit);
	switch ((DWORD)eTransform)
	{
	case 0:
	case 1:
		if (ptUnit->dwClassId < 363 || ptUnit->dwClassId > 364)
			return NULL;
		if (GameGetColor())
			return (BYTE *)ptShift + (eTransform << 8) + 2052;
		return (BYTE *)ptShift + (eTransform << 8) + 4;
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
		break;
	default:
		if (sgfRandTransform)
		{
			eTransform -= 8;
#line 348
			D2ASSERT(eTransform >= 0 && eTransform < NUM_RANDTABLES);
			return sgaabRandTransform[eTransform];
		}
		break;
	}
	if (GameGetColor())
		return (BYTE *)ptShift + (eTransform << 8) + 2052;
	else
		return (BYTE *)ptShift + (eTransform << 8) + 4;
}

DWORD __fastcall PalShiftRollUnique(UNIT *ptUnit, WORD wNameNumber)
{
	SeedSet(&ptUnit->tSeed, ptUnit->dwClassId + wNameNumber);
	return SeedRand(&ptUnit->tSeed, 29) + 9;
}

DWORD __fastcall PalShiftGetGreenBlood(void)
{
	return (DWORD)sgptBlood;
}
