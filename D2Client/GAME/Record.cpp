#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\GAME\\Record.cpp"
#include "../D2Client.h"
#include "../D2Macros.h"

RECORDFILEHEADER sgtReadFileHeader = {0};
PFNHELLFATAL sgpfnFatalPrev = {0};
RECORDHOLDER sgtHolderFirst = {0};
BOOL sgfRecordOption = 0;
BOOL sgfRecord = 0;
BOOL sgfReplayFileRead = 0;
BOOL sgfReplay = 0;
static RECORDHOLDER *sgptHolderCurr = &sgtHolderFirst;

#define RECORD_FILEVERSION 1

static inline RECORDHOLDER *RecordNewHolder(void)
{
	RECORDHOLDER *ptHolder;

#line 53
	ptHolder = (RECORDHOLDER *)D2ALLOC2(sizeof(RECORDHOLDER));
	ptHolder->nRecords = 0;
	ptHolder->nRecordReadCurr = 0;
	sgptHolderCurr->ptNext = ptHolder;
	ptHolder->ptNext = NULL;
	sgptHolderCurr = ptHolder;
	return ptHolder;
}

static inline void RecordAdd(DWORD dwMsg, DWORD dwWParam, DWORD dwLParam)
{
	RECORDHOLDER *ptHolder;
	RECORD *ptRecord;

	ptHolder = sgptHolderCurr;
	if (ptHolder->nRecords >= RECORDS_PER_HOLDER)
		ptHolder = RecordNewHolder();
	ptRecord = &ptHolder->atRecords[ptHolder->nRecords];
	ptHolder->nRecords++;
	ptRecord->nFrame = (int)GameGetFrame();
	ptRecord->dwMsg = dwMsg;
	ptRecord->dwWParam = dwWParam;
	ptRecord->dwLParam = dwLParam;
}

void __fastcall RecordOnWindowMessage(DWORD dwMsg, DWORD dwWParam, DWORD dwLParam)
{
	if (!sgfRecord)
		return;
	switch (dwMsg)
	{
	case WM_KEYDOWN:
		RecordAdd(dwMsg, dwWParam, dwLParam);
		break;
	case WM_CLOSE:
	case WM_KEYUP:
	case WM_CHAR:
	case WM_COMMAND:
	case WM_LBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_RBUTTONDOWN:
	case WM_RBUTTONUP:
		RecordAdd(dwMsg, dwWParam, dwLParam);
		break;
	case WM_MOUSEMOVE:
		RecordAdd(dwMsg, dwWParam, dwLParam);
		break;
	}
}

void __fastcall RecordWriteFile(void)
{
	RECORDFILEHEADER tHeader;
	RECORDHOLDER *ptHolder;
	HANDLE hFile;
	DWORD dwSize;
	DWORD dwWritten;

	hFile = CreateFileA("Record.dr1", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	tHeader.dwVersion = RECORD_FILEVERSION;
	tHeader.nHolders = 1;
	ptHolder = &sgtHolderFirst;
	while (ptHolder->ptNext)
	{
		tHeader.nHolders++;
		ptHolder = ptHolder->ptNext;
	}
	tHeader.nRecords = ptHolder->nRecords + tHeader.nHolders * RECORDS_PER_HOLDER - RECORDS_PER_HOLDER;
	tHeader.nFrames = (int)GameGetFrame();
	tHeader.dwSeed = DungeonActGetMapSeed(ghAct);
	dwSize = sizeof(tHeader);
	WriteFile(hFile, &dwSize, sizeof(dwSize), &dwWritten, NULL);
	WriteFile(hFile, &tHeader, sizeof(tHeader), &dwWritten, NULL);
	for (ptHolder = &sgtHolderFirst; ptHolder; ptHolder = ptHolder->ptNext)
		WriteFile(hFile, ptHolder, ptHolder->nRecords * sizeof(RECORD), &dwWritten, NULL);
	CloseHandle(hFile);
}

void __fastcall RecordFreeHolders(void)
{
	RECORDHOLDER *ptHolder;
	RECORDHOLDER *ptFree;

	ptHolder = sgtHolderFirst.ptNext;
	while (ptHolder)
	{
		ptFree = ptHolder;
		ptHolder = ptHolder->ptNext;
#line 288
		D2FREE2(ptFree);
	}
}

void __fastcall RecordDispatchRecord(RECORD *ptRecord)
{
	DWORD dwUsed;
	DWORD dwResult;

	dwUsed = 0;
	dwResult = 0;
#line 298
	D2ASSERT(ptRecord->nFrame == (int)GameGetFrame ());
	SMsgDispatchMessage(D2GfxWindowGetHandle(), ptRecord->dwMsg, ptRecord->dwWParam, ptRecord->dwLParam, &dwUsed, &dwResult);
}

void __fastcall RecordReadFileForReplay(void)
{
	HANDLE hFile;
	DWORD dwSize;
	DWORD dwRead;
	int nRecords;
	int i;

	if (sgfRecordOption)
	{
		sgfRecordOption = FALSE;
		return;
	}
	sgfReplayFileRead = TRUE;
	hFile = CreateFileA("Record.dr1", GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	ReadFile(hFile, &dwSize, sizeof(dwSize), &dwRead, NULL);
	ReadFile(hFile, &sgtReadFileHeader, sizeof(sgtReadFileHeader), &dwRead, NULL);
	if (sgtReadFileHeader.dwVersion != RECORD_FILEVERSION)
	{
		sgfReplayFileRead = FALSE;
		sgfReplay = FALSE;
	}
	else
	{
		for (i = 0; i < sgtReadFileHeader.nHolders; i++)
		{
			if (i != 0)
				RecordNewHolder();
			nRecords = sgtReadFileHeader.nRecords;
			if (nRecords <= RECORDS_PER_HOLDER)
			{
				sgtHolderFirst.nRecords = nRecords;
#line 256
				D2ASSERT(i + 1 == sgtReadFileHeader.nHolders);
			}
			else
			{
				nRecords = RECORDS_PER_HOLDER;
				sgtHolderFirst.nRecords = nRecords;
			}
			ReadFile(hFile, sgptHolderCurr, nRecords * sizeof(RECORD), &dwRead, NULL);
		}
		sgptHolderCurr = &sgtHolderFirst;
	}
	CloseHandle(hFile);
	GameSetSeed(sgtReadFileHeader.dwSeed);
}

BOOL __fastcall RecordTestRecordOption(void)
{
	return sgfRecordOption;
}

void __stdcall RecordOnFatalError(DWORD dwFile, DWORD dwLine, DWORD dwExpression)
{
	RecordWriteFile();
	if (sgpfnFatalPrev)
		sgpfnFatalPrev(dwFile, dwLine, dwExpression);
}

void __fastcall RecordStartRecording(void)
{
	sgfRecord = TRUE;
	sgpfnFatalPrev = FaultSetAssertHook(RecordOnFatalError);
}

BOOL __fastcall RecordTestRecording(void)
{
	return sgfRecord;
}

void __fastcall RecordStartReplay(void)
{
	sgfReplay = TRUE;
}

BOOL __fastcall RecordTestFileRead(void)
{
	return sgfReplayFileRead;
}

BOOL __fastcall RecordTestReplay(void)
{
	return sgfReplay;
}

void __fastcall RecordSetRecordOption(void)
{
	if (sgfReplayFileRead)
	{
		sgfReplayFileRead = FALSE;
		return;
	}
	sgfRecordOption = TRUE;
}

void __fastcall RecordUpdateReplay(void)
{
	RECORDHOLDER *ptHolder;
	RECORD *ptRecord;
	int nFrame;

	if (!sgfReplay || !sgptHolderCurr)
		return;
	nFrame = (int)GameGetFrame();
	if (nFrame >= sgtReadFileHeader.nFrames)
	{
		sgfReplay = FALSE;
		return;
	}
	ptHolder = sgptHolderCurr;
#line 393
	D2ASSERT(sgptHolderCurr->nRecordReadCurr < RECORDS_PER_HOLDER);
	if (!ptHolder->ptNext && ptHolder->nRecords == ptHolder->nRecordReadCurr)
		return;
	ptRecord = &ptHolder->atRecords[ptHolder->nRecordReadCurr];
	while (ptRecord->nFrame <= nFrame)
	{
		RecordDispatchRecord(ptRecord);
		sgptHolderCurr->nRecordReadCurr++;
		ptHolder = sgptHolderCurr;
		if (!ptHolder->ptNext && ptHolder->nRecords == ptHolder->nRecordReadCurr)
			return;
		if (ptHolder->nRecordReadCurr >= RECORDS_PER_HOLDER)
		{
			ptHolder = ptHolder->ptNext;
			sgptHolderCurr = ptHolder;
		}
		if (!ptHolder)
			return;
		ptRecord = &ptHolder->atRecords[ptHolder->nRecordReadCurr];
	}
}
