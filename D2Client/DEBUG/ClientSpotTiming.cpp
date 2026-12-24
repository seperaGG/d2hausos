#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\DEBUG\\ClientSpotTiming.cpp"
#include "../D2Client.h"
#include "D2Macros.h"

double sgdSpotFreq = 0;
double sgdSpotMillisecondFreq = 0;
SPOTTIMING *sgptSpot = 0;
DWORD sgdwSpot = 0;

BOOL __stdcall CreateDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

typedef long double SPOTX87;

int __fastcall CreateRunDialog(void)
{
	CreateInit();
	ShowCursor(TRUE);
	DialogBoxParamA(sghInst, MAKEINTRESOURCEA(104), D2GfxWindowGetHandle(), (DLGPROC)CreateDlgProc, 0);
	ShowCursor(FALSE);
	CreateFree();
	return 2;
}

void __fastcall ClientSpotTimingInit(void)
{
	SPOTTIMING *ptSpot;

	ptSpot = sgptSpot;
	if (!ptSpot)
	{
		LARGE_INTEGER tFreq;
		SPOTX87 xFreq;
		if (QueryPerformanceFrequency(&tFreq))
		{
			tFreq.QuadPart = (DWORD)tFreq.LowPart;
			xFreq = (SPOTX87)tFreq.QuadPart;
			sgdSpotFreq = (double)(xFreq * 1e-6);
			sgdSpotMillisecondFreq = (double)(xFreq * 0.001);
		}
		else
		{
			sgdSpotFreq = 1.0;
			sgdSpotMillisecondFreq = 1000.0;
		}
#line 43
		ptSpot = (SPOTTIMING *)SMemAlloc(sizeof(SPOTTIMING) * SPOTTIMING_MAX,
			(DWORD)D2_THIS_FILE, __LINE__, 0);
		sgptSpot = ptSpot;
		if (!ptSpot)
			return;
	}
	memset(ptSpot, 0, sizeof(SPOTTIMING) * SPOTTIMING_MAX);
	sgdwSpot = (DWORD)-1;
}

void __fastcall ClientSpotTimingReset(void)
{
	if (sgptSpot)
	{
		memset(sgptSpot, 0, sizeof(SPOTTIMING) * SPOTTIMING_MAX);
		sgdwSpot = (DWORD)-1;
	}
}

void __fastcall ClientSpotTimingFree(void)
{
	if (sgptSpot)
	{
#line 68
		SMemFree(sgptSpot, D2_THIS_FILE, __LINE__, 0);
		sgptSpot = NULL;
	}
}

void __fastcall ClientSpotTimingWriteAndReset(void)
{

	DWORD dwFreq;
	FILE *pFile;
	int nTotal;
	int nTime;
	int i, j;

	if (!sgptSpot)
		return;
	if ((int)sgdwSpot >= SPOTTIMING_MAX)
		sgdwSpot = SPOTTIMING_MAX;
	{ LARGE_INTEGER tFreq; dwFreq = QueryPerformanceFrequency(&tFreq) ? tFreq.LowPart : 0; }
	pFile = fopen("ClientLoopTimes.txt", "w+");
	if (pFile)
	{
		fprintf(pFile, "perf freq\t%d\tFirst\t%d\tLast\t%d\n", dwFreq, sgptSpot[0].anTime[0], sgptSpot[sgdwSpot - 1].anTime[8]);
		fprintf(pFile, "populate\tprocess\tanimate\tquestupdate\tgfxprocess\tenvironment\tdungeonupdate\t" "automapupdate\t\tTotal");
		fprintf(pFile, "\n");
		for (i = 0; i < (int)sgdwSpot; i++)
		{
			nTotal = 0;
			for (j = 1; j < 9; j++)
			{
				nTime = sgptSpot[i].anTime[j] - sgptSpot[i].anTime[j - 1];
				nTotal += nTime;
				if (!nTime)
					fprintf(pFile, "\t");
				else
					fprintf(pFile, "%d\t", nTime);
			}
			fprintf(pFile, "\t%d", nTotal);
			fprintf(pFile, "\n");
		}
		fclose(pFile);
	}
	if (sgptSpot)
	{
		memset(sgptSpot, 0, sizeof(SPOTTIMING) * SPOTTIMING_MAX);
		sgdwSpot = (DWORD)-1;
	}
}
