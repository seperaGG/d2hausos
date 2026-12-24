#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\Core\\MemoryPartitions.cpp"
#include "D2Client.h"
#include "ErrorManager.h"
#include "D2Macros.h"

static int MemClamp(int nValue, int nMin, int nMax)
{
	int nResult;

	if (nValue > nMin)
		nResult = nValue;
	else
		nResult = nMin;
	if (nResult >= nMax)
		nResult = nMax;
	return nResult;
}

void __fastcall MemInitCaches(DWORD dwArg, BOOL fArg)
{
	ERRORMANAGERSYSINFO *pSysInfo;
	DWORD dwPhysical;
	DWORD dwFree;
	DWORD dwSound;
	DWORD dwRest;
	DWORD dwCache;

	pSysInfo = (ERRORMANAGERSYSINFO *)ErrorManagerGetSysInfo();
#line 47
	D2ASSERT(pSysInfo != NULL);
	dwPhysical = pSysInfo->dwTotalPhysMemory;
	if (dwPhysical < 21483520)
	{
		ErrorManagerLog("This machine doesn't have enough physical memory (> %.2f MB) for minimal performance!", dwPhysical * (1.0f / 1048576.0f));
		exit(-1);
	}
	dwFree = dwPhysical - 11534336;
	dwSound = dwFree * 10 / 100;
	dwSound = MemClamp((int)dwSound, 3145728, 5242880);
	SoundHdrSetWaveBudget(dwSound);
	dwRest = dwFree - dwSound;
	if (fArg)
	{
		dwRest -= 4194304;
		D2CMPTileCacheInit(dwArg, 4194304);
	}
	dwRest -= 2097152;
	dwCache = dwRest / 3;
	dwCache = MemClamp((int)dwCache, 25165824, 67108864);
	D2CMPSpriteCacheInit(dwArg, dwCache, 512000, dwFree);
	GfxInit(2097152);
}

DWORD __fastcall MemShutdownCaches(DWORD dwArg)
{
	D2CMPTileCacheShutdown(dwArg);
	D2CMPSpriteCacheShutdown(dwArg);
	return GfxShutdown();
}
