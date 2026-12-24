#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\DATATBLS\\ObjTbls.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "DataTbls.h"
#include <stddef.h>

struct SHRINEDATATABLE
{
	PTSHRINESTXT ptShrinesTxt;
	int nShrineCount;
};
typedef struct SHRINEDATATABLE SHRINEDATATABLE;

struct OBJECTDATATABLE
{
	PTOBJECTSTXT ptObjectsTxt;
	int nObjectCount;
};
typedef struct OBJECTDATATABLE OBJECTDATATABLE;
static SHRINEDATATABLE sgtShrineDataTable = {0};
static OBJECTDATATABLE sgtObjectDataTable = {0};
PTOBJGROUPTXT gptObjGroupTxt = NULL;
int gnObjGroup = 0;

void __fastcall ObjTblsLoadObjects(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"Name", EXCEL_TYPE_STRING, 63, offsetof(OBJECTSTXT, Name), NULL},
			{"Token", EXCEL_TYPE_STRING, 2, offsetof(OBJECTSTXT, Token), NULL},
			{"SpawnMax", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, SpawnMax), NULL},
			{"Selectable0", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Selectable[0]), NULL},
			{"Selectable1", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Selectable[1]), NULL},
			{"Selectable2", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Selectable[2]), NULL},
			{"Selectable3", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Selectable[3]), NULL},
			{"Selectable4", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Selectable[4]), NULL},
			{"Selectable5", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Selectable[5]), NULL},
			{"Selectable6", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Selectable[6]), NULL},
			{"Selectable7", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Selectable[7]), NULL},
			{"TrapProb", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, TrapProb), NULL},
			{"SizeX", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, SizeX), NULL},
			{"SizeY", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, SizeY), NULL},
			{"FrameCnt0", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameCnt[0]), NULL},
			{"FrameCnt1", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameCnt[1]), NULL},
			{"FrameCnt2", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameCnt[2]), NULL},
			{"FrameCnt3", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameCnt[3]), NULL},
			{"FrameCnt4", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameCnt[4]), NULL},
			{"FrameCnt5", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameCnt[5]), NULL},
			{"FrameCnt6", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameCnt[6]), NULL},
			{"FrameCnt7", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameCnt[7]), NULL},
			{"FrameDelta0", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameDelta[0]), NULL},
			{"FrameDelta1", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameDelta[1]), NULL},
			{"FrameDelta2", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameDelta[2]), NULL},
			{"FrameDelta3", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameDelta[3]), NULL},
			{"FrameDelta4", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameDelta[4]), NULL},
			{"FrameDelta5", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameDelta[5]), NULL},
			{"FrameDelta6", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameDelta[6]), NULL},
			{"FrameDelta7", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, FrameDelta[7]), NULL},
			{"CycleAnim0", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, CycleAnim[0]), NULL},
			{"CycleAnim1", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, CycleAnim[1]), NULL},
			{"CycleAnim2", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, CycleAnim[2]), NULL},
			{"CycleAnim3", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, CycleAnim[3]), NULL},
			{"CycleAnim4", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, CycleAnim[4]), NULL},
			{"CycleAnim5", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, CycleAnim[5]), NULL},
			{"CycleAnim6", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, CycleAnim[6]), NULL},
			{"CycleAnim7", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, CycleAnim[7]), NULL},
			{"Lit0", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Lit[0]), NULL},
			{"Lit1", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Lit[1]), NULL},
			{"Lit2", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Lit[2]), NULL},
			{"Lit3", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Lit[3]), NULL},
			{"Lit4", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Lit[4]), NULL},
			{"Lit5", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Lit[5]), NULL},
			{"Lit6", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Lit[6]), NULL},
			{"Lit7", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Lit[7]), NULL},
			{"BlocksLight0", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, BlocksLight[0]), NULL},
			{"BlocksLight1", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, BlocksLight[1]), NULL},
			{"BlocksLight2", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, BlocksLight[2]), NULL},
			{"BlocksLight3", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, BlocksLight[3]), NULL},
			{"BlocksLight4", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, BlocksLight[4]), NULL},
			{"BlocksLight5", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, BlocksLight[5]), NULL},
			{"BlocksLight6", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, BlocksLight[6]), NULL},
			{"BlocksLight7", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, BlocksLight[7]), NULL},
			{"HasCollision0", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, HasCollision[0]), NULL},
			{"HasCollision1", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, HasCollision[1]), NULL},
			{"HasCollision2", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, HasCollision[2]), NULL},
			{"HasCollision3", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, HasCollision[3]), NULL},
			{"HasCollision4", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, HasCollision[4]), NULL},
			{"HasCollision5", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, HasCollision[5]), NULL},
			{"HasCollision6", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, HasCollision[6]), NULL},
			{"HasCollision7", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, HasCollision[7]), NULL},
			{"IsAttackable0", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, IsAttackable0), NULL},
			{"Start0", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Start[0]), NULL},
			{"Start1", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Start[1]), NULL},
			{"Start2", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Start[2]), NULL},
			{"Start3", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Start[3]), NULL},
			{"Start4", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Start[4]), NULL},
			{"Start5", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Start[5]), NULL},
			{"Start6", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Start[6]), NULL},
			{"Start7", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Start[7]), NULL},
			{"OrderFlag0", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, OrderFlag[0]), NULL},
			{"OrderFlag1", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, OrderFlag[1]), NULL},
			{"OrderFlag2", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, OrderFlag[2]), NULL},
			{"OrderFlag3", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, OrderFlag[3]), NULL},
			{"OrderFlag4", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, OrderFlag[4]), NULL},
			{"OrderFlag5", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, OrderFlag[5]), NULL},
			{"OrderFlag6", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, OrderFlag[6]), NULL},
			{"OrderFlag7", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, OrderFlag[7]), NULL},
			{"EnvEffect", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, EnvEffect), NULL},
			{"IsDoor", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, IsDoor), NULL},
			{"BlocksVis", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, BlocksVis), NULL},
			{"Orientation", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Orientation), NULL},
			{"Trans", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Trans), NULL},
			{"PreOperate", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, PreOperate), NULL},
			{"Mode0", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Mode[0]), NULL},
			{"Mode1", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Mode[1]), NULL},
			{"Mode2", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Mode[2]), NULL},
			{"Mode3", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Mode[3]), NULL},
			{"Mode4", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Mode[4]), NULL},
			{"Mode5", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Mode[5]), NULL},
			{"Mode6", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Mode[6]), NULL},
			{"Mode7", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Mode[7]), NULL},
			{"Xoffset", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Xoffset), NULL},
			{"Yoffset", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Yoffset), NULL},
			{"Draw", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Draw), NULL},
			{"HD", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, HD), NULL},
			{"TR", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, TR), NULL},
			{"LG", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, LG), NULL},
			{"RA", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, RA), NULL},
			{"LA", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, LA), NULL},
			{"RH", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, RH), NULL},
			{"LH", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, LH), NULL},
			{"SH", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, SH), NULL},
			{"S1", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, S[0]), NULL},
			{"S2", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, S[1]), NULL},
			{"S3", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, S[2]), NULL},
			{"S4", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, S[3]), NULL},
			{"S5", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, S[4]), NULL},
			{"S6", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, S[5]), NULL},
			{"S7", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, S[6]), NULL},
			{"S8", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, S[7]), NULL},
			{"TotalPieces", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, TotalPieces), NULL},
			{"XSpace", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, XSpace), NULL},
			{"YSpace", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, YSpace), NULL},
			{"Red", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Red), NULL},
			{"Green", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Green), NULL},
			{"Blue", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Blue), NULL},
			{"SubClass", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, SubClass), NULL},
			{"NameOffset", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, NameOffset), NULL},
			{"MonsterOK", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, MonsterOK), NULL},
			{"OperateRange", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, OperateRange), NULL},
			{"ShrineFunction", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, ShrineFunction), NULL},
			{"Act", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Act), NULL},
			{"Restore", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Restore), NULL},
			{"RestoreVirgins", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, RestoreVirgins), NULL},
			{"Parm0", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Parm[0]), NULL},
			{"Parm1", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Parm[1]), NULL},
			{"Parm2", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Parm[2]), NULL},
			{"Parm3", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Parm[3]), NULL},
			{"Parm4", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Parm[4]), NULL},
			{"Parm5", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Parm[5]), NULL},
			{"Parm6", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Parm[6]), NULL},
			{"Parm7", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Parm[7]), NULL},
			{"Lockable", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Lockable), NULL},
			{"Gore", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Gore), NULL},
			{"Sync", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Sync), NULL},
			{"Flicker", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Flicker), NULL},
			{"Beta", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Beta), NULL},
			{"nTgtFX", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, nTgtFX), NULL},
			{"nTgtFY", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, nTgtFY), NULL},
			{"nTgtBX", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, nTgtBX), NULL},
			{"nTgtBY", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, nTgtBY), NULL},
			{"Damage", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Damage), NULL},
			{"CollisionSubst", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, CollisionSubst), NULL},
			{"Left", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Left), NULL},
			{"Top", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Top), NULL},
			{"Width", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Width), NULL},
			{"Height", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, Height), NULL},
			{"OperateFn", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, OperateFn), NULL},
			{"PopulateFn", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, PopulateFn), NULL},
			{"ClientFn", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, bClientProcessFunction), NULL},
			{"InitFn", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, InitFn), NULL},
			{"Overlay", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, Overlay), NULL},
			{"BlockMissile", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, BlockMissile), NULL},
			{"DrawUnder", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, DrawUnder), NULL},
			{"OpenWarp", EXCEL_TYPE_BYTE, 0, offsetof(OBJECTSTXT, OpenWarp), NULL},
			{"AutoMap", EXCEL_TYPE_DWORD, 0, offsetof(OBJECTSTXT, AutoMap), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	int i;
	DWORD j;

	sgtObjectDataTable.ptObjectsTxt = (PTOBJECTSTXT)DataTblsAllocAndTokenize(hArchive, "objects", tDesc, &sgtObjectDataTable.nObjectCount, sizeof(OBJECTSTXT));
	for (i = 0; i < sgtObjectDataTable.nObjectCount; i++)
	{
		PTOBJECTSTXT ptObject = &sgtObjectDataTable.ptObjectsTxt[i];
		memset(ptObject->wszName, 0, 128);
		(void)D2LangUnicodestrncpy(ptObject->wszName, StrGetStringByKey(ptObject->Name), 64);
		for (j = 0; j < arrsize(ptObject->FrameCnt); j++)
			ptObject->FrameCnt[j] <<= 8;
	}
}

PTOBJECTSTXT __stdcall ObjTblsGetObject(DWORD nIndex)
{
#line 221
	D2ASSERT((int)nIndex < sgtObjectDataTable.nObjectCount);
	D2ASSERT((int)nIndex >= 0);
	return &sgtObjectDataTable.ptObjectsTxt[nIndex];
}

void __fastcall ObjTblsFreeObjects(void)
{
	DataTblsFreeBlock(sgtObjectDataTable.ptObjectsTxt);
	sgtObjectDataTable.ptObjectsTxt = NULL;
	sgtObjectDataTable.nObjectCount = 0;
}

void __fastcall ObjTblsFreeObjGroup(void)
{
	DataTblsFreeBlock(gptObjGroupTxt);
	gptObjGroupTxt = NULL;
	gnObjGroup = 0;
}

PTOBJGROUPTXT __fastcall ObjTblsLoadObjGroup(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"ID0", EXCEL_TYPE_DWORD, 0, offsetof(OBJGROUPTXT, ID[0]), NULL},
			{"DENSITY0", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, DENSITY[0]), NULL},
			{"PROB0", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, PROB[0]), NULL},
			{"ID1", EXCEL_TYPE_DWORD, 0, offsetof(OBJGROUPTXT, ID[1]), NULL},
			{"DENSITY1", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, DENSITY[1]), NULL},
			{"PROB1", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, PROB[1]), NULL},
			{"ID2", EXCEL_TYPE_DWORD, 0, offsetof(OBJGROUPTXT, ID[2]), NULL},
			{"DENSITY2", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, DENSITY[2]), NULL},
			{"PROB2", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, PROB[2]), NULL},
			{"ID3", EXCEL_TYPE_DWORD, 0, offsetof(OBJGROUPTXT, ID[3]), NULL},
			{"DENSITY3", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, DENSITY[3]), NULL},
			{"PROB3", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, PROB[3]), NULL},
			{"ID4", EXCEL_TYPE_DWORD, 0, offsetof(OBJGROUPTXT, ID[4]), NULL},
			{"DENSITY4", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, DENSITY[4]), NULL},
			{"PROB4", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, PROB[4]), NULL},
			{"ID5", EXCEL_TYPE_DWORD, 0, offsetof(OBJGROUPTXT, ID[5]), NULL},
			{"DENSITY5", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, DENSITY[5]), NULL},
			{"PROB5", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, PROB[5]), NULL},
			{"ID6", EXCEL_TYPE_DWORD, 0, offsetof(OBJGROUPTXT, ID[6]), NULL},
			{"DENSITY6", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, DENSITY[6]), NULL},
			{"PROB6", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, PROB[6]), NULL},
			{"ID7", EXCEL_TYPE_DWORD, 0, offsetof(OBJGROUPTXT, ID[7]), NULL},
			{"DENSITY7", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, DENSITY[7]), NULL},
			{"PROB7", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, PROB[7]), NULL},
			{"SHRINES", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, SHRINES), NULL},
			{"WELLS", EXCEL_TYPE_BYTE, 0, offsetof(OBJGROUPTXT, WELLS), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	gptObjGroupTxt = (PTOBJGROUPTXT)DataTblsAllocAndTokenize(hArchive, "objgroup", tDesc, &gnObjGroup, sizeof(OBJGROUPTXT));
	return gptObjGroupTxt;
}

PTOBJGROUPTXT __stdcall ObjTblsGetObjGroup(DWORD nIndex)
{
	if (gnObjGroup > (int)nIndex)
		return &gptObjGroupTxt[nIndex];
	return NULL;
}

PTSHRINESTXT __fastcall ObjTblsLoadShrines(HD2ARCHIVE hArchive)
{
	EXCELCOLDESC tDesc[] =
		{
			{"Code", EXCEL_TYPE_BYTE, 0, offsetof(SHRINESTXT, bCode), NULL},
			{"Arg0", EXCEL_TYPE_DWORD, 0, offsetof(SHRINESTXT, Arg0), NULL},
			{"Arg1", EXCEL_TYPE_DWORD, 0, offsetof(SHRINESTXT, Arg1), NULL},
			{"Duration in frames", EXCEL_TYPE_DWORD, 0, offsetof(SHRINESTXT, nDurationInFrames), NULL},
			{"reset time in minutes", EXCEL_TYPE_BYTE, 0, offsetof(SHRINESTXT, bResetTimeInMinutes), NULL},
			{"rarity", EXCEL_TYPE_BYTE, 0, offsetof(SHRINESTXT, rarity), NULL},
			{"view name", EXCEL_TYPE_STRING, 31, offsetof(SHRINESTXT, szViewName), NULL},
			{"niftyphrase", EXCEL_TYPE_STRING, 127, offsetof(SHRINESTXT, niftyphrase), NULL},
			{"effectclass", EXCEL_TYPE_BYTE, 0, offsetof(SHRINESTXT, effectclass), NULL},
			{"LevelMin", EXCEL_TYPE_DWORD, 0, offsetof(SHRINESTXT, LevelMin), NULL},
			{"end", EXCEL_TYPE_END, 0, 0, NULL},
	};

	sgtShrineDataTable.ptShrinesTxt = (PTSHRINESTXT)DataTblsAllocAndTokenize(hArchive, "shrines", tDesc, &sgtShrineDataTable.nShrineCount, sizeof(SHRINESTXT));
	return sgtShrineDataTable.ptShrinesTxt;
}

PTSHRINESTXT __stdcall ObjTblsGetShrine(DWORD nIndex)
{
#line 351
	D2ASSERT((int)nIndex < sgtShrineDataTable.nShrineCount);
	D2ASSERT((int)nIndex >= 0);
	return &sgtShrineDataTable.ptShrinesTxt[nIndex];
}

int __fastcall ObjTblsGetShrineCount(void)
{
	return sgtShrineDataTable.nShrineCount;
}

void __fastcall ObjTblsFreeShrines(void)
{
	DataTblsFreeBlock(sgtShrineDataTable.ptShrinesTxt);
	sgtShrineDataTable.ptShrinesTxt = NULL;
	sgtShrineDataTable.nShrineCount = 0;
}
