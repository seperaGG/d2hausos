#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\Stats\\States.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "FogImports.h"

void __stdcall StatsUnitSetActiveStateBit(HUNIT hUnit, int nShift, BOOL fSet)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return;

#line 1100
	D2ASSERT(nShift < UNIT_STATE_NUM_STATES);

	(&ptStats->dwChangedStates0)[nShift >> 5] |= FoggdwBitMasks[nShift & 31];

	if (fSet)
		(&ptStats->dwStates0)[nShift >> 5] |= FoggdwBitMasks[nShift & 31];
	else
		(&ptStats->dwStates0)[nShift >> 5] &= FoggdwInvBitMasks[nShift & 31];

	UnitRoomAddToChangedList(hUnit);
}

DWORD __stdcall StatsGetState(HUNIT hUnit, DWORD dwShift)
{
	STATS_STRUCT *ptStats;
	DWORD *pdwPending;
	int nShift = (int)dwShift;

	if (!((int)hUnit->eType < 0)) {
		if ((int)hUnit->eType > 1 && hUnit->eType != UNIT_MISSILE)
			return 0;

		ptStats = hUnit->ptStats;
#line 1135
		D2ASSERT(ptStats);

#line 1136
		D2ASSERT(nShift < UNIT_STATE_NUM_STATES);

		pdwPending = &ptStats->dwStates0 + (nShift >> 5);
		return *pdwPending & FoggdwBitMasks[nShift & 31]; }
	return 0;
}

void __stdcall StatsUnitSetActiveStateValue(HUNIT hUnit, int nShift, BOOL fSet)
{
	STATS_STRUCT *ptStats;
	DWORD *pdwActive;

#line 1156
	D2ASSERT((STATS_STRUCT *)UnitGetStats (hUnit));
	ptStats = hUnit->ptStats;

#line 1157
	D2ASSERT(nShift < UNIT_STATE_NUM_STATES);

	if (fSet)
	{ pdwActive = &ptStats->dwChangedStates0 + (nShift >> 5); *pdwActive |= FoggdwBitMasks[nShift & 31]; }
	else
	{ pdwActive = &ptStats->dwChangedStates0 + (nShift >> 5); *pdwActive &= FoggdwInvBitMasks[nShift & 31]; }

	UnitRoomAddToChangedList(hUnit);
}

DWORD __stdcall StatsUnitTestActiveStateBit(HUNIT hUnit, int nShift)
{
	STATS_STRUCT *ptStats;
	DWORD *pdwActive;

#line 1174
	D2ASSERT(UnitGetStats(hUnit));
	ptStats = hUnit->ptStats;

#line 1175
	D2ASSERT(nShift < UNIT_STATE_NUM_STATES);

	pdwActive = &ptStats->dwChangedStates0 + (nShift >> 5);
	return *pdwActive & FoggdwBitMasks[nShift & 31];
}

void __stdcall StatsUnitClearActiveStates(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return;
	memset(&ptStats->dwChangedStates0, 0, UNIT_STATE_BLOCKS * sizeof(DWORD));
}

BOOL __stdcall StatsUnitTestAnyActiveState(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;
	DWORD *pdwActive;
	int i;

	ptStats = hUnit->ptStats;
#line 1204
	D2ASSERT(ptStats);

	i = 0;
	pdwActive = &ptStats->dwChangedStates0;
	for (; i < UNIT_STATE_BLOCKS; i++)
	{
		if (pdwActive[i] != 0)
			return TRUE;
	}
	return FALSE;
}

DWORD *__stdcall StatsUnitGetChangedFlags(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

#line 1221
	D2ASSERT(hUnit);
	ptStats = hUnit->ptStats;
#line 1223
	D2ASSERT(ptStats);
	return &ptStats->dwChangedStates0;
}

void __stdcall StatsUnitCommitPendingFlags(HUNIT hUnit, DWORD dwBoss)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
#line 1239
	D2ASSERT(ptStats);

	if (dwBoss != 0)
	{
		ptStats->dwChangedStates0 |= ptStats->dwStates0;
		ptStats->dwChangedStates1 |= ptStats->dwStates1 & 2147483647;
		ptStats->dwChangedStates2 |= ptStats->dwStates2;
		ptStats->dwChangedStates3 |= ptStats->dwStates3 & 0xFFBFFCF2;
		ptStats->dwChangedStates4 |= ptStats->dwStates4 & 0xFBFFFFFF;

		ptStats->dwStates0 = 0;
		ptStats->dwStates1 &= 0x80000000;
		ptStats->dwStates2 = 0;
		ptStats->dwStates3 &= 4195085;
		ptStats->dwStates4 &= 67108864;
	}
	else if (hUnit->eType == UNIT_PLAYER)
	{
		ptStats->dwChangedStates0 |= ptStats->dwStates0;
		ptStats->dwChangedStates1 |= ptStats->dwStates1;
		ptStats->dwChangedStates2 |= ptStats->dwStates2;
		ptStats->dwChangedStates3 |= ptStats->dwStates3 & 0xFFBFEDFD;
		ptStats->dwChangedStates4 |= ptStats->dwStates4;
		ptStats->dwStates0 = 0;
		ptStats->dwStates1 = 0;
		ptStats->dwStates2 = 0;
		ptStats->dwStates3 &= 4198914;
		ptStats->dwStates4 = 0;
	}
	else
	{
		ptStats->dwChangedStates0 |= ptStats->dwStates0 & 0xFFFFFFFD;
		ptStats->dwChangedStates1 |= ptStats->dwStates1 & 2147483647;
		ptStats->dwChangedStates2 |= ptStats->dwStates2;
		ptStats->dwChangedStates3 |= ptStats->dwStates3 & 0xFFBFF4F2;
		ptStats->dwChangedStates4 |= ptStats->dwStates4 & 0xFBFF7FFF;

		ptStats->dwStates0 &= 2;
		ptStats->dwStates1 &= 0x80000000;
		ptStats->dwStates2 = 0;
		ptStats->dwStates3 &= 4197133;
		ptStats->dwStates4 &= 67141632;
	}

	UnitRoomAddToChangedList(hUnit);
}

DWORD *__stdcall StatsUnitGetPendingFlags(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
#line 1329
	D2ASSERT(ptStats);

	return &ptStats->dwStates0;
}

DWORD __fastcall StatsGetFive(void)
{
	return 5;
}

BOOL __stdcall StatsTestStateInOverlayGroup(int nShift)
{
	return StatsTestStateInSet(nShift, 872415544, 1048383, 0, 0, 540540928);
}

#pragma auto_inline(off)
static BOOL __fastcall StatsTestStateInSet(int nShift, DWORD dwFlagBlock0, DWORD dwFlagBlock1, DWORD dwFlagBlock2, DWORD dwFlagBlock3, DWORD dwFlagBlock4)
{
	DWORD dwFlags;
	int nFlagBlock;
	DWORD dwMask;

	dwMask = 1;
	dwFlags = 0;
#line 1356
	D2ASSERT(nShift < UNIT_STATE_NUM_STATES);

	nFlagBlock = nShift / 32;
	dwMask <<= nShift % 32;
#line 1361
	D2ASSERT(nFlagBlock < UNIT_STATE_BLOCKS);

	switch (nFlagBlock)
	{
	case 0:
		dwFlags = dwFlagBlock0;
		break;
	case 1:
		dwFlags = dwFlagBlock1;
		break;
	case 2:
		dwFlags = dwFlagBlock2;
		break;
	case 3:
		dwFlags = dwFlagBlock3;
		break;
	case 4:
		dwFlags = dwFlagBlock4;
		break;
	}

	return (dwFlags & dwMask) != 0;
}
#pragma auto_inline(on)

BOOL __stdcall StatsTestStateSharedList(int nShift)
{
	return StatsTestStateInSet(nShift, 143131136, 1065353216, 33554432, 393216, 268444671);
}

BOOL __stdcall StatsTestStateSharedListBase(int nShift)
{
	return StatsTestStateInSet(nShift, 143131136, 1065353216, 0, 393216, 0);
}

BOOL __stdcall StatsUnitTestHasAction(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->dwStates1 & 1073774592)
		return TRUE;
	if (ptStats->dwStates2 & 17825792)
		return TRUE;
	return (ptStats->dwStates4 & 4423680) != 0;
}

BOOL __stdcall StatsUnitTestOverlayGroup(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->dwStates0 & 872415544)
		return TRUE;
	if (ptStats->dwStates1 & 1048383)
		return TRUE;
	return (ptStats->dwStates4 & 540540928) != 0;
}

BOOL __stdcall StatsTestStatePassesOn(int nShift)
{
	return StatsTestStateInSet(nShift, 312, 1247010, 0, 0, 0);
}

BOOL __stdcall StatsTestStateStoresStat(int nShift)
{
	return StatsTestStateInSet(nShift, 0xE71B4F38, 1955845939, 0xC3840000, 19006114, 0xB0B825FF);
}

BOOL __stdcall StatsTestStateLastSix(int nShift)
{
	return StatsTestStateInSet(nShift, 0, 0, 0, 0xFC000000, 0);
}

BOOL __stdcall StatsUnitTestLastSix(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	return (ptStats->dwStates3 & 0xFC000000) != 0;
}

void __stdcall StatsUnitClearLastSix(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return;
	ptStats->dwChangedStates3 |= ptStats->dwStates3 & 0xFC000000;
	ptStats->dwStates3 &= 67108863;
	UnitRoomAddToChangedList(hUnit);
}

BOOL __stdcall StatsTestStateSendsValue(int nShift)
{
	return StatsTestStateInSet(nShift, 0xA54BAD38, 805328163, 0xC1840000, 131746, 0x922021FD);
}

BOOL __stdcall StatsTestStateSendsTwoValues(int nShift)
{
	return StatsTestStateInSet(nShift, 1064960, 164352, 33554432, 0xFD200004, 546314242);
}

BOOL __stdcall StatsTestStateSetAll(int nShift)
{
	return StatsTestStateInSet(nShift, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
}

BOOL __stdcall StatsTestStateSetNoneA(int nShift)
{
	return StatsTestStateInSet(nShift, 0, 0, 0, 0, 0);
}

BOOL __stdcall StatsTestStateSetNoneB(int nShift)
{
	return StatsTestStateInSet(nShift, 0, 0, 0, 0, 0);
}

DWORD __stdcall StatsUnitGetZero(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
#line 1611
	D2ASSERT(ptStats);

	return 0;
}

BOOL __fastcall StatsUnitTestFormState(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	return (ptStats->dwStates4 & 6144) != 0;
}

BOOL __stdcall StatsUnitTestMatchState(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->dwStates1 & 0x80000000)
		return TRUE;
	if (ptStats->dwStates2 & 536870912)
		return TRUE;
	if (ptStats->dwStates3 & 8388608)
		return TRUE;
	return (ptStats->dwStates4 & 6144) != 0;
}

BOOL __stdcall StatsUnitTestLightColor(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->dwStates0 & 2050)
		return TRUE;
	if (ptStats->dwStates1 & 4096)
		return TRUE;
	return (ptStats->dwStates2 >> 26) & 1;
}

BOOL __stdcall StatsUnitTestToHitRaised(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->dwStates0 & 134217728)
		return TRUE;
	if (ptStats->dwStates1 & 131328)
		return TRUE;
	return (ptStats->dwStates4 & 1048578) != 0;
}

BOOL __stdcall StatsUnitTestDamageRaised(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->dwStates0 & 134217728)
		return TRUE;
	if (ptStats->dwStates1 & 148482)
		return TRUE;
	if (ptStats->dwStates2 & 33554432)
		return TRUE;
	if (ptStats->dwStates3 & 2097152)
		return TRUE;
	return (ptStats->dwStates4 & 1048578) != 0;
}

BOOL __stdcall StatsUnitTestArmorClassRaised(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->dwStates0 & 68191232)
		return TRUE;
	if (ptStats->dwStates1 & 32)
		return TRUE;
	if (ptStats->dwStates2 & 0x83000000)
		return TRUE;
	return (ptStats->dwStates4 & 4097) != 0;
}

BOOL __stdcall StatsUnitTestFireResistRaised(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->dwStates0 & 264)
		return TRUE;
	return (ptStats->dwStates4 & 0x80000008) != 0;
}

BOOL __stdcall StatsUnitTestColdResistRaised(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->dwStates0 & 272)
		return TRUE;
	return (ptStats->dwStates4 & 0x80000010) != 0;
}

BOOL __stdcall StatsUnitTestLightResistRaised(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->dwStates0 & 288)
		return TRUE;
	return (ptStats->dwStates4 & 0x80000004) != 0;
}

BOOL __stdcall StatsUnitTestPoisonResistRaised(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	return (ptStats->dwStates4 & 0x80000020) != 0;
}

BOOL __stdcall StatsUnitTestToHitLowered(HUNIT hUnit)
{
	return FALSE;
}

BOOL __stdcall StatsUnitTestDamageLowered(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->dwStates0 & 589824)
		return TRUE;
	return (ptStats->dwStates2 >> 25) & 1;
}

BOOL __stdcall StatsUnitTestArmorClassLowered(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (ptStats == NULL)
		return FALSE;
	if (ptStats->dwStates0 & 537001984)
		return TRUE;
	if (ptStats->dwStates2 & 33554432)
		return TRUE;
	if (ptStats->dwStates3 & 131072)
		return TRUE;
	return (ptStats->dwStates4 >> 28) & 1;
}

BOOL __stdcall StatsUnitTestFireResistLowered(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return FALSE;
	if (ptStats->dwStates0 & 536870912)
		return TRUE;
	return (ptStats->dwStates1 >> 29) & 1;
}

BOOL __stdcall StatsUnitTestColdResistLowered(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return FALSE;
	if (ptStats->dwStates0 & 536870912)
		return TRUE;
	return (ptStats->dwStates1 >> 29) & 1;
}

BOOL __stdcall StatsUnitTestLightResistLowered(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return FALSE;
	if (ptStats->dwStates0 & 536870912)
		return TRUE;
	return (ptStats->dwStates1 >> 29) & 1;
}

BOOL __stdcall StatsUnitTestPoisonResistLowered(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return FALSE;
	return (ptStats->dwStates1 >> 29) & 1;
}

BOOL __stdcall StatsUnitTestOwnedState(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return FALSE;
	return (ptStats->dwStates1 & 169869312) != 0;
}

BOOL __stdcall StatsTestStateOwned(int nShift)
{
	return StatsTestStateInSet(nShift, 0, 169869312, 0, 0, 0);
}

BOOL __stdcall StatsUnitTestStateKept(HUNIT hUnit, int nShift)
{
	if (hUnit->eType == UNIT_MONSTER)
		return StatsTestStateInSet(nShift, 2, 0x80000000, 0, 4197133, 67141632);
	return StatsTestStateInSet(nShift, 0, 0, 0, 4198914, 0);
}

BOOL __stdcall StatsTestStateGroupA(int nShift)
{
	return StatsTestStateInSet(nShift, 2, 0, 0, 2048, 0);
}

BOOL __stdcall StatsUnitTestStateGroupA(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return FALSE;
	if ((BYTE)ptStats->dwStates0 & 2)
		return TRUE;
	return (ptStats->dwStates3 >> 11) & 1;
}

BOOL __stdcall StatsTestStateGroupB(int nShift)
{
	return StatsTestStateInSet(nShift, 2, 0x80000000, 0, 8390920, 67108864);
}

BOOL __stdcall StatsUnitTestStateGroupB(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return FALSE;
	if ((BYTE)ptStats->dwStates0 & 2)
		return TRUE;
	if (ptStats->dwStates1 & 0x80000000)
		return TRUE;
	if (ptStats->dwStates3 & 8390920)
		return TRUE;
	return (ptStats->dwStates4 & 67108864) != 0;
}

BOOL __stdcall StatsUnitTestRegenBaseOnly(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return FALSE;
	if (ptStats->dwStates0 & 4)
		return TRUE;
	if (ptStats->dwStates1 & 1074790400)
		return TRUE;
	if (ptStats->dwStates3 & 2)
		return TRUE;
	return FALSE;
}

BOOL __stdcall StatsUnitTestStateGroupC(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return FALSE;
	if ((BYTE)ptStats->dwStates0 & 2)
		return TRUE;
	if (ptStats->dwStates1 & 0x80000000)
		return TRUE;
	if (ptStats->dwStates3 & 12585225)
		return TRUE;
	return (ptStats->dwStates4 & 67141632) != 0;
}

BOOL __stdcall StatsUnitTestNoColors(HUNIT hUnit)
{
	STATS_STRUCT *ptStats;

	ptStats = hUnit->ptStats;
	if (!ptStats)
		return FALSE;
	if (ptStats->dwStates0 & 4)
		return TRUE;
	return (ptStats->dwStates1 >> 30) & 1;
}
