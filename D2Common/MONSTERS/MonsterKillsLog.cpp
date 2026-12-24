#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\Monsters\\MonsterKillsLog.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "../DATATBLS/DataTbls.h"

void __stdcall MonsterKillsLogSetFlags(DWORD dwPlayer, int eType)
{
	DWORD *pdw;

	pdw = (DWORD *)UnitGetPlrInfo((HUNIT)dwPlayer);
#line 25
	D2ASSERT(eType < NUM_MONSTERCLASS);
	pdw[10 + eType] |= 0xF0000000;
}

void __stdcall MonsterKillsLogIncrement(DWORD dwPlayer, int eType)
{
	DWORD *pdw;
	DWORD dwFlags, dwOldCount;

	pdw = (DWORD *)UnitGetPlrInfo((HUNIT)dwPlayer);
#line 38
	D2ASSERT(eType < NUM_MONSTERCLASS);
	dwFlags = pdw[10 + eType] & 0xF0000000;
	dwOldCount = pdw[10 + eType] & 268435455;
	pdw[10 + eType] = dwOldCount + 1;
	if (dwOldCount > 1000000)
		pdw[10 + eType] = 1000000;
	pdw[10 + eType] |= dwFlags;
}

DWORD __stdcall MonsterKillsLogGetCount(DWORD dwPlayer, int eType)
{
	DWORD *pdw;

	pdw = (DWORD *)UnitGetPlrInfo((HUNIT)dwPlayer);
#line 58
	D2ASSERT(eType < NUM_MONSTERCLASS);
	return pdw[10 + eType] & 268435455;
}

BOOL __stdcall MonsterKillsLogTestFlags(DWORD dwPlayer, int eType)
{
	DWORD *pdw;

	pdw = (DWORD *)UnitGetPlrInfo((HUNIT)dwPlayer);
#line 72
	D2ASSERT(eType < NUM_MONSTERCLASS);
	return (pdw[10 + eType] & 0xF0000000) != 0;
}

void __stdcall MonsterKillsLogClearRecord(DWORD dwPlayer)
{
	DWORD *pdw;
	int i;

	pdw = (DWORD *)UnitGetPlrInfo((HUNIT)dwPlayer);
	for (i = 0; i < NUM_MONSTERCLASS; i++)
		pdw[10 + i] = 0;
}
