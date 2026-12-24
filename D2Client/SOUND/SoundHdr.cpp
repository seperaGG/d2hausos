#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\Sound\\SoundHdr.cpp"
#include "../D2Client.h"
#include "../DataTbls.h"
#include "D2Macros.h"

SOUNDHEADER *sgptSoundHeaderTable = 0;
SOUNDENVIRON *sgptSoundEnvironTable = 0;
static SOUNDHDRNODE *sgptSoundHdrLoaded = 0;
DWORD sgdwSoundHdrTick = 0;
DWORD sgdwSoundHdr10145f08 = 0;
DWORD sgdwSoundHdr10145f0c = 0;
DWORD sgdwSoundHdrAsyncCount = 0;
DWORD sgdwSoundHdrBudget = 0;
DWORD sgdwSoundHdrBytes = 0;

void __fastcall SoundHdrUpdateWaves(DWORD dwTick);
void __fastcall SoundHdrUnloadWave(int eSound);

#define ESOUNDENVIRON_NONE		0
#define NUM_ESOUNDENVIRONS		36
#define ESOUNDDATASTATE_NONE	0
#define ESOUND_FIRST_LOCAL		2303
#define ESOUND_LAST_LOCAL		3553
#define ESOUND_FIRST_MUSIC		3554
#define ESOUND_LAST_MUSIC		3586

static void __fastcall SoundHdrLoadTables(void);

static void SoundHdrAsyncDone(SOUNDHEADER *ptHeader)
{
#line 59
	D2ASSERT(ptHeader->eDataState == ESOUNDDATASTATE_ASYNCLOADING);
	ptHeader->pbWaveData = (void *)FogAsyncDataGetBuffer(ptHeader->dwAsyncHandle);
	ptHeader->dwWaveSize = FogAsyncDataGetSize(ptHeader->dwAsyncHandle);
	ptHeader->eDataState = ESOUNDDATASTATE_LOADED;
	SoundChanReadHeaderWave(ptHeader);
	sgdwSoundHdrAsyncCount--;
}

SOUNDHEADER * __fastcall SoundHdrGet(int eSound)
{
	if (!sgptSoundHeaderTable)
		return NULL;
#line 92
	D2ASSERT(eSound >= ESOUND_NONE && eSound < NUM_SOUNDS);
	return &sgptSoundHeaderTable[eSound];
}

int __fastcall SoundHdrGetGroupFirst(int eSound)
{
	if (!sgptSoundHeaderTable)
		return 0;
	return SoundHdrGet(eSound)->nGroupFirst;
}

BYTE __fastcall SoundHdrGetGroupSize(int eSound)
{
	if (!sgptSoundHeaderTable)
		return 0;
	return SoundHdrGet(eSound)->GroupSize;
}

DWORD __fastcall SoundHdrGetLoop(int eSound)
{
	if (!sgptSoundHeaderTable)
		return 0;
	return SoundHdrGet(eSound)->Loop;
}

DWORD __fastcall SoundHdrGetPlayerLevelId(void)
{
	UNIT *ptPlayer;
	DWORD hRoom;

	ptPlayer = UnitGetPlayer();
	if (!ptPlayer)
		return 0;
	hRoom = UnitGetPathRoom_018(ptPlayer);
	if (!hRoom)
		return 0;
	return DungeonRoomGetLevelId_r3(hRoom);
}

DWORD __fastcall SoundHdrGetPlayerSoundEnv(void)
{
	UNIT *ptPlayer;
	DWORD hRoom;
	DWORD dwLevel;

	dwLevel = 0;
	ptPlayer = UnitGetPlayer();
	if (ptPlayer)
	{
		hRoom = UnitGetPathRoom_018(ptPlayer);
		if (hRoom)
			dwLevel = DungeonRoomGetLevelId_r3(hRoom);
	}
	if (!dwLevel)
		return 0;
	return ((LEVELDATAREC *)LvlTblsGetLevelData_9zg(dwLevel))->SoundEnv;
}

SOUNDENVIRON * __fastcall SoundHdrGetEnviron(int eSoundEnviron)
{
#line 161
	D2ASSERT(eSoundEnviron >= ESOUNDENVIRON_NONE && eSoundEnviron < NUM_ESOUNDENVIRONS);
	if (!sgptSoundEnvironTable)
		return NULL;
	return &sgptSoundEnvironTable[eSoundEnviron];
}

void __fastcall SoundHdrInit(void)
{
	if (!D2SoundGetDirectSound())
		return;
	SoundHdrLoadTables();
	SoundChanInit();
	SoundInstInit();
	SoundSongInit();
	UnitSndInit();
	D2SoundSmpSetMasterVolume(255);
	sgdwSoundHdrTick = 0;
	sgdwSoundHdr10145f08 = 0;
	sgdwSoundHdr10145f0c = 0;
	sgdwSoundHdrAsyncCount = 0;
}

static void __fastcall SoundHdrLoadTables(void)
{
	EXCELCOLDESC atSoundCols[] =
	{
		{ "Filename",       EXCEL_TYPE_STRING, 59, 0 },
		{ "Volume",         EXCEL_TYPE_BYTE,   0,    60 },
		{ "Group Size",     EXCEL_TYPE_BYTE,   0,    61 },
		{ "Loop",           EXCEL_TYPE_BYTE,   0,    62 },
		{ "Fade In",        EXCEL_TYPE_BYTE,   0,    63 },
		{ "Fade Out",       EXCEL_TYPE_BYTE,   0,    64 },
		{ "Defer Inst",     EXCEL_TYPE_BYTE,   0,    65 },
		{ "Stop Inst",      EXCEL_TYPE_BYTE,   0,    66 },
		{ "Duration",       EXCEL_TYPE_WORD,   0,    67 },
		{ "Compound",       EXCEL_TYPE_WORD,   0,    69 },
		{ "Falloff",        EXCEL_TYPE_DWORD,  0,    71 },
		{ "Reverb",         EXCEL_TYPE_BYTE,   0,    75 },
		{ "Cache",          EXCEL_TYPE_BYTE,   0,    76 },
		{ "Async Only",     EXCEL_TYPE_BYTE,   0,    77 },
		{ "Priority",       EXCEL_TYPE_BYTE,   0,    78 },
		{ "Stream",         EXCEL_TYPE_BYTE,   0,    79 },
		{ "Stereo",         EXCEL_TYPE_BYTE,   0,    80 },
		{ "Tracking",       EXCEL_TYPE_BYTE,   0,    81 },
		{ "Solo",           EXCEL_TYPE_BYTE,   0,    82 },
		{ "Music Vol",      EXCEL_TYPE_BYTE,   0,    83 },
		{ "Block 1",        EXCEL_TYPE_DWORD,  0,    84 },
		{ "Block 2",        EXCEL_TYPE_DWORD,  0,    88 },
		{ "Block 3",        EXCEL_TYPE_DWORD,  0,    92 },
		{ "end",            EXCEL_TYPE_END,    0,    0 },
	};
	EXCELCOLDESC atEnvironCols[] =
	{
		{ "Song",               EXCEL_TYPE_DWORD,  0,    0 },
		{ "Day Ambience",       EXCEL_TYPE_DWORD,  0,    4 },
		{ "Night Ambience",     EXCEL_TYPE_DWORD,  0,    8 },
		{ "Day Event",          EXCEL_TYPE_DWORD,  0,    12 },
		{ "Night Event",        EXCEL_TYPE_DWORD,  0,    16 },
		{ "Event Delay",        EXCEL_TYPE_DWORD,  0,    20 },
		{ "Indoors",            EXCEL_TYPE_BYTE,   0,    24 },
		{ "Material 1",         EXCEL_TYPE_DWORD,  0,    28 },
		{ "Material 2",         EXCEL_TYPE_DWORD,  0,    32 },
		{ "EAX Environ",        EXCEL_TYPE_DWORD,  0,    36 },
		{ "EAX Env Size",       EXCEL_TYPE_DWORD,  0,    40 },
		{ "EAX Env Diff",       EXCEL_TYPE_DWORD,  0,    44 },
		{ "EAX Room Vol",       EXCEL_TYPE_DWORD,  0,    48 },
		{ "EAX Room HF",        EXCEL_TYPE_DWORD,  0,    52 },
		{ "EAX Decay Time",     EXCEL_TYPE_DWORD,  0,    56 },
		{ "EAX Decay HF",       EXCEL_TYPE_DWORD,  0,    60 },
		{ "EAX Reflect",        EXCEL_TYPE_DWORD,  0,    64 },
		{ "EAX Reflect Delay",  EXCEL_TYPE_DWORD,  0,    68 },
		{ "EAX Reverb",         EXCEL_TYPE_DWORD,  0,    72 },
		{ "EAX Rev Delay",      EXCEL_TYPE_DWORD,  0,    76 },
		{ "EAX Room Roll",      EXCEL_TYPE_DWORD,  0,    80 },
		{ "EAX Air Absorb",     EXCEL_TYPE_DWORD,  0,    84 },
		{ "end",                EXCEL_TYPE_END,    0,    0 },
	};
	char szPath[MAX_PATH];
	DWORD dwSize;
	void *pBuffer;
	DWORD hFile;
	int nSize;
	DWORD *pdwClear;
	int i;
	int eSound;
	int nFirst;
	int nGroup;
	SOUNDHEADER *ptHeader;
	BYTE nBlock;

#line 231
	D2ASSERT(sgptSoundHeaderTable == NULL);
#line 232
	D2ASSERT(sgptSoundEnvironTable == NULL);

	wsprintfA(szPath, "%s\\sounds.txt", "DATA\\GLOBAL\\EXCEL");
	pBuffer = ArchiveAllocBufferAndRead((HD2ARCHIVE)D2WinArchiveGetArchive(),
#line 236
		szPath, &dwSize, D2_THIS_FILE, __LINE__);
	hFile = ExcelOpen_aqf(pBuffer, dwSize);
	nSize = (int)ExcelFileGetRowCount_008(hFile);
#line 240
	D2ASSERT(nSize == NUM_SOUNDS);
#line 242
	sgptSoundHeaderTable = (SOUNDHEADER *)D2ALLOC2(NUM_SOUNDS * sizeof(SOUNDHEADER));
	memset(sgptSoundHeaderTable, 0, NUM_SOUNDS * sizeof(SOUNDHEADER));
	ExcelParseRecords_lx8(hFile, atSoundCols, sgptSoundHeaderTable, NUM_SOUNDS, sizeof(SOUNDHEADER));
	ExcelFileFree_rwu(hFile);

	wsprintfA(szPath, "%s\\soundenviron.txt", "DATA\\GLOBAL\\EXCEL");
	pBuffer = ArchiveAllocBufferAndRead((HD2ARCHIVE)D2WinArchiveGetArchive(),
#line 249
		szPath, &dwSize, D2_THIS_FILE, __LINE__);
	hFile = ExcelOpen_aqf(pBuffer, dwSize);
	nSize = (int)ExcelFileGetRowCount_008(hFile);
#line 253
	D2ASSERT(nSize == NUM_ESOUNDENVIRONS);
#line 255
	sgptSoundEnvironTable = (SOUNDENVIRON *)D2ALLOC2(NUM_ESOUNDENVIRONS * sizeof(SOUNDENVIRON));
	pdwClear = (DWORD *)sgptSoundEnvironTable;
	for (i = 0; i < NUM_ESOUNDENVIRONS * (int)sizeof(SOUNDENVIRON) / 4; i++)
		pdwClear[i] = 0;
	ExcelParseRecords_lx8(hFile, atEnvironCols, sgptSoundEnvironTable, NUM_ESOUNDENVIRONS, sizeof(SOUNDENVIRON));
	ExcelFileFree_rwu(hFile);

	nGroup = 1;
	nFirst = 0;
	for (eSound = 1; eSound < NUM_SOUNDS; eSound++)
	{
		ptHeader = &sgptSoundHeaderTable[eSound];
		if (nFirst != 0 && eSound >= nFirst && eSound < nFirst + nGroup)
			ptHeader->nGroupFirst = nFirst;
		else
			ptHeader->nGroupFirst = eSound;
		if (ptHeader->GroupSize)
		{
			nFirst = eSound;
			nGroup = ptHeader->GroupSize;
		}
		else
			ptHeader->GroupSize = 1;
		for (nBlock = 0; nBlock < 3; nBlock++)
		{
			if (ptHeader->adwBlocks[nBlock] == (DWORD)-1)
				break;
		}
		ptHeader->bNumBlocks = nBlock;
	}
}

void __fastcall SoundHdrShutdown(void)
{
	int eSound;

	if (!D2SoundGetDirectSound())
		return;
	SoundChanStopAll();
	SoundInstStopAll();
	SoundInstShutdown();
	SoundChanShutdownForHdr();
	if (sgptSoundEnvironTable)
	{
#line 298
		D2FREE2(sgptSoundEnvironTable);
		sgptSoundEnvironTable = NULL;
	}
	if (!sgptSoundHeaderTable)
		return;
	for (eSound = 1; eSound < NUM_SOUNDS; eSound++)
		SoundHdrUnloadWave(eSound);
#line 309
	D2FREE2(sgptSoundHeaderTable);
	sgptSoundHeaderTable = NULL;
}

void __fastcall SoundHdrChangeRefCount(int eSound, int nDelta)
{
	SOUNDHEADER *ptFirst;
	SOUNDHEADER *ptHeader;
	int eMember;

	if (!eSound || !sgptSoundHeaderTable)
		return;
	ptFirst = SoundHdrGet(eSound);
	if (!ptFirst)
		return;
	if (!ptFirst->dwRefCount && nDelta == -1)
		return;
	for (eMember = ptFirst->nGroupFirst; eMember < ptFirst->nGroupFirst + ptFirst->GroupSize; eMember++)
	{
		ptHeader = SoundHdrGet(eMember);
#line 383
		D2ASSERT(ptHeader->dwRefCount > 0 || nDelta != -1);
		ptHeader->dwRefCount += nDelta;
	}
}

void __fastcall SoundHdrClearRefCount(int eSound)
{
	SOUNDHEADER *ptHeader;
	int eMember;

	if (!eSound || !sgptSoundHeaderTable)
		return;
	ptHeader = SoundHdrGet(eSound);
	if (!ptHeader)
		return;
	for (eMember = ptHeader->nGroupFirst; eMember < ptHeader->nGroupFirst + ptHeader->GroupSize; eMember++)
		SoundHdrGet(eMember)->dwRefCount = 0;
}

void __fastcall SoundHdrUpdateWaves(DWORD dwTick)
{
	BOOL fFirst;
	int eSound;
	SOUNDHEADER *ptHeader;

	if (!sgptSoundHeaderTable)
		return;
	fFirst = dwTick == 0;
	if (dwTick && dwTick - sgdwSoundHdr10145f08 < 25)
		return;
	for (eSound = 1; eSound <= ESOUND_FIRST_LOCAL - 1; eSound++)
	{
		ptHeader = &sgptSoundHeaderTable[eSound];
		if (ptHeader->eDataState == ESOUNDDATASTATE_NONE && (ptHeader->dwRefCount || ptHeader->Cache))
		{
			if (!fFirst && (sgdwSoundHdrAsyncCount >= 15 || dwTick - sgdwSoundHdr10145f0c < 250))
				continue;
			SoundHdrLoadWave(eSound, fFirst, TRUE);
		}
		if (ptHeader->eDataState == ESOUNDDATASTATE_ASYNCLOADING && FogAsyncDataIsLoaded(ptHeader->dwAsyncHandle))
			SoundHdrAsyncDone(ptHeader);
	}
	sgdwSoundHdr10145f08 = dwTick;
}
DWORD __fastcall SoundHdrGetTick(void)
{
	return sgdwSoundHdrTick;
}

void __fastcall SoundHdrUpdateFrame(void)
{
	if (!SoundChanGetActive())
		return;
	SoundEnvUpdate(sgdwSoundHdrTick);
	SoundSongUpdate(sgdwSoundHdrTick);
	SoundHdrUpdateWaves(sgdwSoundHdrTick);
	SoundInstUpdate(sgdwSoundHdrTick);
	SoundChanReleaseFinished();
	sgdwSoundHdrTick++;
	Sleep(0);
}

void __fastcall SoundHdrStopAll(void)
{
	SoundChanStopAll();
	SoundInstStopAll();
}

void __fastcall SoundHdrUnloadWave(int eSound)
{
	SOUNDHEADER *ptHeader;

	ptHeader = SoundHdrGet(eSound);
	if (ptHeader->eDataState == ESOUNDDATASTATE_NONE)
		return;
#line 505
	D2ASSERT(!SoundChannelFind(eSound));
	sgdwSoundHdrBytes -= ptHeader->dwWaveSize;
	D2SoundUtilListRemove(&sgptSoundHdrLoaded, eSound);
	ptHeader->dwLastUseTick = 0;
	if (ptHeader->dwAsyncHandle)
	{
		AsyncDataFree(ptHeader->dwAsyncHandle);
		ptHeader->dwAsyncHandle = 0;
	}
	else
	{
#line 530
		D2FREE2(ptHeader->pbWaveData);
	}
	ptHeader->pbWaveData = NULL;
	ptHeader->eDataState = ESOUNDDATASTATE_NONE;
}

static BOOL SoundHdrUnloadOldest(int nPass, BOOL fRecent, DWORD dwNow)
{
	SOUNDHDRNODE *ptNode;
	SOUNDHEADER *ptOther;
	int eOther;

	for (ptNode = sgptSoundHdrLoaded; ptNode; ptNode = ptNode->ptNext)
	{
		eOther = ptNode->eSound;
		ptOther = SoundHdrGet(eOther);
		if (nPass == 0 && (ptOther->dwRefCount || ptOther->Cache))
			continue;
		if (fRecent && dwNow - ptOther->dwLastUseTick < 750)
			continue;
		if (SoundChannelFind(eOther))
			continue;
		SoundHdrUnloadWave(eOther);
		return TRUE;
	}
	return FALSE;
}

void __fastcall SoundHdrLoadWave(int eSound, BOOL fWait, BOOL fRecent)
{
	SOUNDHEADER *ptHeader;
	DWORD dwNow;
	DWORD dwNow2;
	DWORD dwLimit;
	DWORD dwSize;
	BOOL fFreed;
	int nPass;
	char szFilename[MAX_SOUND_PATH];
	DWORD hArchive;
	DWORD *pdwSize;
	DWORD hAsync;
	DWORD hFile;

	ptHeader = SoundHdrGet(eSound);
	dwNow = sgdwSoundHdrTick;
	if (ptHeader->bUnplayable)
		return;
	if (ptHeader->eDataState == ESOUNDDATASTATE_LOADED)
		return;
	if (ptHeader->eDataState == ESOUNDDATASTATE_ASYNCLOADING && !fWait)
		return;
	if (ptHeader->eDataState == ESOUNDDATASTATE_ASYNCLOADING && fWait)
	{
		SoundHdrAsyncDone(ptHeader);
		return;
	}
	if (ptHeader->eDataState != ESOUNDDATASTATE_NONE)
		return;
	SoundHdrWriteFilename(eSound, szFilename);
	if (!SafesockOpenStormFile(szFilename, &hFile))
	{
		ptHeader->bUnplayable = 1;
		return;
	}
	dwSize = SafesockGetStormFileSize(hFile, 0);
	SafesockCloseStormFile(hFile);
	if (sgdwSoundHdrBytes + dwSize > sgdwSoundHdrBudget)
	{
		dwLimit = sgdwSoundHdrBudget - dwSize;
		dwNow2 = sgdwSoundHdrTick;
		while (sgdwSoundHdrBytes > dwLimit)
		{
			fFreed = FALSE;
			nPass = 0;
			do
			{
				if (SoundHdrUnloadOldest(nPass, fRecent, dwNow2))
					fFreed = TRUE;
				if (!fWait)
					break;
				nPass++;
			}
			while (nPass <= 1);
			if (!fFreed)
			{
				sgdwSoundHdr10145f0c = dwNow;
				return;
			}
		}
	}
	if (fWait)
	{

		pdwSize = &ptHeader->dwWaveSize;
		ptHeader->pbWaveData = ArchiveAllocBufferAndRead((HD2ARCHIVE)D2WinArchiveGetArchive(),
#line 673
			szFilename, pdwSize, D2_THIS_FILE, __LINE__);
#line 674
		D2ASSERT(ptHeader->pbWaveData && ptHeader->dwWaveSize);
		sgdwSoundHdrBytes += ptHeader->dwWaveSize;
		SoundHdrMarkWaveUsed(eSound);
		ptHeader->eDataState = ESOUNDDATASTATE_LOADED;
		SoundChanReadHeaderWave(ptHeader);
		return;
	}
#line 699
	hAsync = (DWORD)AsyncDataLoad(0, szFilename, 1, 0, -1, 0, 0, D2_THIS_FILE, __LINE__);
	ptHeader->dwAsyncHandle = hAsync;
	if (!ptHeader->dwAsyncHandle)
		return;
	ptHeader->dwWaveSize = FogAsyncDataGetSize(ptHeader->dwAsyncHandle);
	sgdwSoundHdrBytes += ptHeader->dwWaveSize;
	SoundHdrMarkWaveUsed(eSound);
	ptHeader->eDataState = ESOUNDDATASTATE_ASYNCLOADING;
	sgdwSoundHdrAsyncCount++;
}

float __fastcall SoundHdrGetFalloffNear(int eSound)
{
	switch ((DWORD)SoundHdrGet(eSound)->Falloff)
	{
	case 0:
		return 60.0f;
	case 1:
		return 60.0f;
	case 2:
		return 200.0f;
	case 3:
		return 400.0f;
	case 4:
		return 2000.0f;
	default:
		return 60.0f;
	}
}

float __fastcall SoundHdrGetFalloffFar(int eSound)
{
	switch ((DWORD)SoundHdrGet(eSound)->Falloff)
	{
	case 0:
		return 400.0f;
	case 2:
		return 1000.0f;
	case 3:
		return 1500.0f;
	case 4:
		return 2000.0f;
	case 1:
	default:
		return 700.0f;
	}
}

int __fastcall SoundHdrRollGroupSound(int eSound)
{
	SOUNDHEADER *ptHeader;
	int nAvoid;
	int nSound;
	int i;
	BOOL fPlayed;

	if (!sgptSoundHeaderTable)
		return eSound;
	ptHeader = SoundHdrGet(eSound);
	if (ptHeader->GroupSize <= 1)
		return eSound;
	nAvoid = ptHeader->GroupSize - 1;
	if (nAvoid >= 2)
		nAvoid = 2;
	if (ptHeader->GroupSize <= 3 && !SoundSongRollBelow(ptHeader->GroupSize + 1))
		nAvoid--;
	do
	{
		nSound = (int)SoundSongRollBelow(ptHeader->GroupSize) + eSound;
		fPlayed = FALSE;
		for (i = 0; i < nAvoid; i++)
		{
			if (nSound == (&ptHeader->nLastPlayed)[i])
			{
				fPlayed = TRUE;
				break;
			}
		}
	}
	while (fPlayed);
	return nSound;
}

void __fastcall SoundHdrSetWaveBudget(DWORD dwBytes)
{
	sgdwSoundHdrBudget = dwBytes;
}

void __fastcall SoundHdrWriteFilename(int eSound, char *szFilename)
{
	SOUNDHEADER *ptHeader;

	ptHeader = SoundHdrGet(eSound);
	if (eSound >= ESOUND_FIRST_LOCAL && eSound <= ESOUND_LAST_LOCAL)
		strcpy(szFilename, "DATA\\LOCAL");
	else
		strcpy(szFilename, "DATA\\GLOBAL");
	if (eSound >= ESOUND_FIRST_MUSIC && eSound <= ESOUND_LAST_MUSIC)
		strcat(szFilename, "\\MUSIC\\");
	else
		strcat(szFilename, "\\SFX\\");
#line 843
	D2ASSERT(strlen(szFilename) + strlen(ptHeader->szFilename) < MAX_SOUND_PATH);
	strcat(szFilename, ptHeader->szFilename);
}

void __fastcall SoundHdrMarkWaveUsed(int eSound)
{
	SoundHdrGet(eSound)->dwLastUseTick = sgdwSoundHdrTick;
	D2SoundUtilListRemove(&sgptSoundHdrLoaded, eSound);
	(void)D2SoundUtilListAppend(&sgptSoundHdrLoaded, eSound);
}

void __fastcall SoundHdrNothing(void)
{
}
