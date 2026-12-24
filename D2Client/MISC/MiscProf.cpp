#include "D2Client.h"

struct PROFTIMING
{
	LARGE_INTEGER tStart;
	DWORD dwZoneIndex;
	PROFTIMING *ProfZoneStart(DWORD dwZone);
};

PROFTIMING *PROFTIMING::ProfZoneStart(DWORD dwZone)
{
	PROFTIMING *ptTiming = this;

	QueryPerformanceCounter(&ptTiming->tStart);
	ptTiming->dwZoneIndex = dwZone;
	return ptTiming;
}

void __fastcall ProfZoneEnd(PROFTIMING *ptTiming)
{
	ProfZoneAccumulate_nlhRaw(ptTiming->dwZoneIndex, (unsigned __int64)ptTiming->tStart.QuadPart);
}
