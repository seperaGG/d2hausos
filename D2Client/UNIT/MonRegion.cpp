#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\Unit\\MonRegion.cpp"
#include "D2Client.h"
#include "D2Macros.h"

DWORD sgadwMonRegion[109] = {0};
DWORD sgdwMonRegionSeed = 0;
BOOL sgfMonRegion = 0;

void __fastcall MonRegionInit(void)
{
	int i;

	sgdwMonRegionSeed = 0;
	sgfMonRegion = 0;
	for (i = 0; i < 109; i++)
		sgadwMonRegion[i] = 0;
}

void __fastcall MonRegionRegenerate(DWORD dwSeed)
{
	D2SEED tSeed;
	BOOL fMade;
	UNIT *hCtrlUnit;
	DWORD hRoom;

	SeedInit_99f(&tSeed);
	SeedSet_zey(&tSeed, dwSeed);
	fMade = sgfMonRegion;
	sgdwMonRegionSeed = dwSeed;
	if (fMade)
		MonsterRegionFreeLevelPopulation_qhf(0, sgadwMonRegion);
	MonsterRegionCreatePopulation_6r0(0, sgadwMonRegion, &tSeed, dwSeed);
	hCtrlUnit = UnitGetPlayer();
#line 42
	D2ASSERT(hCtrlUnit);
	hRoom = UnitGetPathRoom_018(hCtrlUnit);
#line 44
	D2ASSERT(hRoom);
	GfxLoadActCofTable(DrlgGetActNum_8(0, DungeonRoomGetLevelId_r3(hRoom)));
	sgfMonRegion = 1;
}

DWORD *__fastcall MonRegionGet(BOOL *pfMade)
{
	*pfMade = sgfMonRegion;
	return sgadwMonRegion;
}
