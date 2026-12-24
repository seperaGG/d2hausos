#ifndef D2GAME_FOGLOCK_H
#define D2GAME_FOGLOCK_H

#include <windows.h>

/* Fog 1.03's timed lock: Fog exports the four variables, the function stands in its header */
extern "C"
{
	extern __declspec(dllimport) CRITICAL_SECTION gcsCriticalSectionTimer;
	extern __declspec(dllimport) BOOL gfTimeCriticalSections;
	extern __declspec(dllimport) __int64 gqwCriticalSectionTimer[];
}

#ifdef FOG_ENTER_CRITICAL_SECTION_LATE
static __inline void FogEnterCriticalSection(CRITICAL_SECTION *ptLock, int nLine);
#else
__inline void FogEnterCriticalSection(CRITICAL_SECTION *ptLock, int nLine)
{
	if (gfTimeCriticalSections)
	{
		LARGE_INTEGER tStart;
		LARGE_INTEGER tEnd;
		__int64 qwTime;

		QueryPerformanceCounter(&tStart);
		EnterCriticalSection(ptLock);
		QueryPerformanceCounter(&tEnd);
		qwTime = tEnd.QuadPart - tStart.QuadPart;
		EnterCriticalSection(&gcsCriticalSectionTimer);
		gqwCriticalSectionTimer[nLine] += qwTime;
		LeaveCriticalSection(&gcsCriticalSectionTimer);
	}
	else
		EnterCriticalSection(ptLock);
}
#endif

#endif
