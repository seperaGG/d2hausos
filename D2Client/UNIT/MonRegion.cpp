#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Unit\\MonRegion.cpp"
#include "D2Client.h"
#include "D2Macros.h"

DWORD sgadwMonRegion[133] = {0};
DWORD sgdwMonRegionSeed = 0;
BOOL sgfMonRegion = 0;

void __fastcall MonRegionInit(void)
{
	int i;

	sgdwMonRegionSeed = 0;
	sgfMonRegion = 0;
	for (i = 0; i < 133; i++)
		sgadwMonRegion[i] = 0;
}

void __fastcall MonRegionRegenerate(DWORD dwSeed)
{
	D2SEED tSeed;
	BOOL fMade;
	UNIT *hCtrlUnit;
	DWORD hRoom;

	SeedInit(&tSeed);
	SeedSet(&tSeed, dwSeed);
	fMade = sgfMonRegion;
	sgdwMonRegionSeed = dwSeed;
	if (fMade)
		MonsterRegionFreeLevelPopulation(0, sgadwMonRegion);
	MonsterRegionCreatePopulation(0, sgadwMonRegion, &tSeed, dwSeed, GameGetDifficulty());
	hCtrlUnit = UnitGetPlayer();
#line 42
	D2ASSERT(hCtrlUnit);
	hRoom = UnitGetPathRoom(hCtrlUnit);
#line 44
	D2ASSERT(hRoom);
	GfxLoadActCofTable(DrlgGetActNum(0, D2CommonDungeonRoomGetLevelId(hRoom)));
	sgfMonRegion = 1;
}

DWORD *__fastcall MonRegionGet(BOOL *pfMade)
{
	*pfMade = sgfMonRegion;
	return sgadwMonRegion;
}
