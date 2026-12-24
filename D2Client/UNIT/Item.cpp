#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\Item.cpp"
#define D2RE_NO_PROGRAM_NEW
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

static WORD sgwRArmClass;
static WORD sgwLArmClass;

static void __fastcall ItemSetLightColor(UNIT *ptUnit);
void __fastcall ItemDestroyStatList(UNIT *hItem);
static void __fastcall ItemOnStatListCallback(DWORD dwUnit, DWORD dwState);

#define NUM_ITEMMODES		7
#define MAX_CHOOSE_LIST		512
#define NUM_ITEMSETS		18
#define ITEM_MODE_INVBELT	2
#define ITEMMODTYPE_ANY		0

#define ITEMSDataGetModType(hItem)   \
	ITEMSDataGetModTypeRaw((DWORD)(hItem))
#define ITEMSIsWeapon(hItem)	D2CommonITEMSIsWeapon(hItem)
#define UnitGetType(hUnit)	((hUnit)->eType)

#define ITEM_RANDOM(ptSeed, dwMax)	((dwMax) ? SeedRand(ptSeed, dwMax) : 0)

struct MAGICITEMMODSDATATBLDESC
{
 	int			nSize;
 	MAGICAFFIXTXT	*ptItemMods;
 	MAGICAFFIXTXT	*ptSuffixes;
 	MAGICAFFIXTXT	*ptPrefixes;
};
struct RAREITEMMODSDATATBLDESC
{
 	int			nSize;
 	RAREAFFIXTXT	*ptItemMods;
 	RAREAFFIXTXT	*ptSuffixes;
 	RAREAFFIXTXT	*ptPrefixes;
};
struct SETITEMMODSDATATBLDESC
{
 	DWORD		nSize;
 	SETITEMSTXT	*ptItemMods;
};
struct COUNTEDDATATBLDESC
{
 	DWORD		dwSize;
 	void		*ptItemMods;
};

struct ITEMBRIEF
{
 	DWORD		dwClassId;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bMode;
 	DWORD		dwFlags;
 	BYTE		bPage;
 	BYTE		bCategory;
 	int			nSocketed;
};

#pragma pack(push, 1)
struct SCMD_ITEMEX
{
 	BYTE		bCmd;
 	BYTE		bAction;
 	BYTE		bSize;
 	BYTE		bLook;
 	DWORD		dwId;
 	BYTE		abItem[244];
};

struct SCMD_ITEMUNITEX
{
 	BYTE		bCmd;
 	BYTE		bAction;
 	BYTE		bSize;
 	BYTE		bLook;
 	DWORD		dwId;
 	BYTE		bUnitType;
 	DWORD		dwUnitId;
 	BYTE		abItem[244];
};
#pragma pack(pop)

#define ITEM_VERSION		89
#define ITEM_FLAG_RECREATE	1
#define ITEMSTestFlags(dwFlags, dwMask)	ITEMSMaskFlags(dwFlags, dwMask)
#define ITEM_UNPACK_BRIEF(ptCmd, ptInfo, nHead)	ITEMSUnpackBrief((ptCmd)->abItem, (ptCmd)->bSize - (nHead), FALSE, ptInfo)

struct ITEMCHOOSENODE
{
 	int			nIndex;
 	void		*ptStat;
};

static void __fastcall ItemSetLightColor(UNIT *ptUnit);
static void __fastcall ItemSetLightRadius(UNIT *ptUnit);
void __fastcall ItemSetListStatLights(UNIT *ptUnit, DWORD dwItem, DWORD dwClearList);
static UNIT *__fastcall ItemCreateFromMessageEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo, WORD wX, WORD wY, BOOL fOwn);
static void __fastcall ItemRecountWornItems(UNIT *hUnit, BOOL fClampToMax);
static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce);
static void __fastcall ItemAddToInventoryGrid(WORD wX, WORD wY, BYTE bPage, UNIT *hOwner, UNIT *hItem);
static void __fastcall ItemValidateWornItems(UNIT *hUnit, DWORD dwArg);

static struct
{
	ITEMSOUND sgatItemSound[43];
	WORD sgawNumItemSounds[4];
	ITEMSTATFN sgatStatFn[2];
	int sgnStatFns[1];
	DWORD sgadw1010e860[2];
	DWORD sgn1010e868[1];
	DWORD sgadw1010e86c[5];
	DWORD sgn1010e880[1];
} sgtItemData =
{
	{
		{ 0, 0 },
		{ 205, 12 },
		{ 206, 12 },
		{ 207, 12 },
		{ 208, 12 },
		{ 211, 12 },
		{ 212, 12 },
		{ 213, 12 },
		{ 215, 12 },
		{ 217, 12 },
		{ 218, 12 },
		{ 221, 12 },
		{ 223, 12 },
		{ 224, 12 },
		{ 225, 12 },
		{ 227, 12 },
		{ 229, 12 },
		{ 230, 12 },
		{ 231, 12 },
		{ 232, 12 },
		{ 233, 14 },
		{ 236, 12 },
		{ 237, 14 },
		{ 239, 12 },
		{ 240, 12 },
		{ 241, 12 },
		{ 243, 10 },
		{ 244, 12 },
		{ 245, 12 },
		{ 246, 12 },
		{ 247, 12 },
		{ 248, 12 },
		{ 249, 12 },
		{ 209, 12 },
		{ 210, 12 },
		{ 219, 12 },
		{ 220, 12 },
		{ 214, 12 },
		{ 226, 12 },
		{ 242, 12 },
		{ 250, 12 },
		{ 222, 12 },
		{ 234, 12 },
	},
	{
		43, 0,
		0, 0,
	},
	{
		{ 89, ItemSetLightRadius, ItemSetLightRadius },
		{ 90, ItemSetLightColor, ItemSetLightColor },
	},
	{
		2,
	},
	{
		0,
		2,
	},
	{
		2,
	},
	{
		0,
		1,
		4,
		2,
		6,
	},
	{
		5,
	},
};

static void __fastcall ItemSetLightColor(UNIT *ptUnit)
{
	DWORD dwLight = ptUnit->field_84;
	int nColor;
	BYTE bRed, bGreen, bBlue;

	if (!dwLight)
		return;
	nColor = StatsGetTotalValue(ptUnit, 90);
	if (nColor)
	{
		bRed = (BYTE)(nColor >> 16);
		bGreen = (BYTE)(nColor >> 8);
		bBlue = (BYTE)nColor;
	}
	else
	{
		bRed = 255;
		bGreen = 255;
		bBlue = 255;
	}
	DLightMapSetColor((LIGHT *)dwLight, bRed, bGreen, bBlue);
}

static void __fastcall ItemSetLightRadius(UNIT *ptUnit)
{
	DWORD dwLight = ptUnit->field_84;
	MONSTATS *ptMonStats;
	int nRadius, nBase;

	if (!dwLight)
		return;
	if (ptUnit->eType == UNIT_PLAYER)
		nBase = 13;
	else
	{
		ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptUnit->dwClassId);
		nBase = MonsterUnitGetBestSlotRank(ptUnit);
		if (nBase < ptMonStats->Light)
			nBase = ptMonStats->Light;
	}
	nRadius = StatsGetTotalValue(ptUnit, 89) + nBase;
	DLightMapSetRadiusNow((LIGHT *)dwLight, nRadius);
}

DWORD __fastcall ItemSetStatLights(UNIT *ptUnit, DWORD dwItem)
{
	int nValue;
	int i;

	for (i = 0; i < sgtItemData.sgnStatFns[0]; i++)
	{
		if (dwItem)
			nValue = StatsGetTotalValue(dwItem, sgtItemData.sgatStatFn[i].nStat);
		else
			nValue = StatsGetTotalValue(ptUnit, sgtItemData.sgatStatFn[i].nStat);
		if (nValue && sgtItemData.sgatStatFn[i].pfn04)
			sgtItemData.sgatStatFn[i].pfn04(ptUnit);
	}
	return sgtItemData.sgnStatFns[0];
}

void __fastcall ItemSetListStatLights(UNIT *ptUnit, DWORD dwItem, DWORD dwClearList)
{
	DWORD hList;
	DWORD hOwnList;
	int nValue, nOld;
	int i, j;

	for (i = 0; i < sgtItemData.sgnStatFns[0]; i++)
	{
		if (dwItem)
			nValue = StatsGetTotalValue(dwItem, sgtItemData.sgatStatFn[i].nStat);
		else
		{
			hList = StatsFindListByMask(ptUnit, 4096);
#line 225
			D2ASSERT(hList);
			nValue = StatsListGetValueA(hList, sgtItemData.sgatStatFn[i].nStat);
		}
		if (nValue && sgtItemData.sgatStatFn[i].pfn08)
		{
			if (dwClearList)
			{
				hOwnList = StatsFindListByMask(ptUnit, 4096);
				if (hOwnList)
				{
					for (j = 0; j < sgtItemData.sgnStatFns[0]; j++)
					{
						nOld = StatsListGetValueA(hOwnList, sgtItemData.sgatStatFn[j].nStat);
						if (nOld)
							StatsListAddValue(hOwnList, sgtItemData.sgatStatFn[j].nStat, -nOld);
					}
				}
			}
			sgtItemData.sgatStatFn[i].pfn08(ptUnit);
		}
	}
}

void __fastcall ItemRemoveStatsFromUnit(UNIT *hItem, UNIT *hUnit, DWORD dwArg3, DWORD dwClampToMax)
{
	DWORD hInventory;
	DWORD eUnitType;

	if (hUnit)
	{
		eUnitType = hUnit->eType;
		if (eUnitType == UNIT_PLAYER)
		{
			hInventory = hUnit->ptInventory;
			INVENTORYFindEquippedMatch(hInventory);
		}
#line 359
		if (!ITEMSDataTestFlagsDebug(hItem, 256) || dwArg3)
			StatsUnitRemoveDye(hUnit, hItem);
		if (dwClampToMax)
		{
			StatsUnitClampToMax(hUnit);
			ItemSetListStatLights(hUnit, (DWORD)hItem, 0);
		}
		else
		{
			ItemSetListStatLights(hUnit, (DWORD)hItem, 0);
		}
		SkillsUpdateItemSkills(hUnit, hItem, TRUE);
	}
}

void __fastcall ItemChangeMode(UNIT *ptUnit, DWORD hRoom, int nX, int nY, int nMode, BOOL fNewItem)
{
	ITEMSTXT *ptItemStats;
	DWORD dwArg;
	DWORD dwInst;

#line 574
	D2ASSERT(nMode < NUM_ITEMMODES);
	ptUnit->dwMode = nMode;
	UnitRoomLeave(ptUnit);
	switch (ptUnit->dwMode)
	{
	case 5:
		UnitInitPosition(0, ptUnit, hRoom, nX, nY);
		UnitSetCollision(ptUnit, hRoom, nX, nY);
		AddUnitToRoom(ptUnit, hRoom);
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		UnitInitModeAnim(ptUnit);
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(ptUnit->dwClassId);
		if (ptItemStats)
		{
			dwArg = sgtItemData.sgatItemSound[ptItemStats->sound].dwDelay;
			SoundInstCreateOrReuse(216, ptUnit, 0, 0, 0);
			dwInst = SoundInstCreateOrReuse(sgtItemData.sgatItemSound[ptItemStats->sound].dwSound, ptUnit, dwArg, 0, 0);
			SoundInstSetVolume(dwInst, 180);
		}
		break;
	case 3:
		UnitInitPosition(0, ptUnit, hRoom, nX, nY);
		UnitSetCollision(ptUnit, hRoom, nX, nY);
		AddUnitToRoom(ptUnit, hRoom);
		ptUnit->dwFlags0 |= CUNITFLAG_02;
		UnitInitModeAnim(ptUnit);
		break;
	case 4:
		SoundInstCreateOrReuse(235, NULL, 0, 0, 0);
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		break;
	case 0:
	case 1:
	case 2:
	case 6:
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		break;
	default:
#line 610
		D2ASSERT(0);
	}
	ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~12) | CUNITFLAG_20;
	if (fNewItem)
	{
		ITEMSDataSetFlags(ptUnit, 16, 1);
		StatsUnitAllocStats(ptUnit, 0);
		StatsUnitLinkList(ptUnit, StatsAllocList(0, 64, 0, 4, ptUnit->dwId));
		if (ITEMSGetTypeHasInv(ptUnit) && !ptUnit->ptInventory)
			ptUnit->ptInventory = INVENTORYCreate(0, ptUnit->dwId, ptUnit->eType, ptUnit->dwClassId, 1);
	}
}

void __fastcall ItemDestroy(UNIT *ptUnit)
{
	DWORD hRoom;

	GfxDestroyUnitInfo(ptUnit);
	if (ITEMSGetTypeHasInv(ptUnit))
	{
		UnitDestroyInventoryItems(ptUnit, FALSE);
		INVENTORYDestroy(ptUnit->ptInventory);
		ptUnit->ptInventory = 0;
	}
	StatsUnitFreeStats(ptUnit);
	if (ghAct)
	{
		UnitClearCollision(ptUnit);
		hRoom = UnitGetPathRoom(ptUnit);
		if (UnitRoomTestUnitInRoom(hRoom, ptUnit))
			UnitRoomRemoveUnit(ptUnit);
	}
}

void __fastcall ItemUpdate(UNIT *ptUnit)
{
#line 658
	D2ASSERT(ptUnit);
	switch (ptUnit->dwMode)
	{
	case 5:
		if (UnitTestAnimComplete(ptUnit))
		{
			ptUnit->dwMode = 3;
			GfxUnitAddOverlay(ptUnit, 70, 6, 8, 0, 0, 8, 0);
		}
		else
			UnitStepAnimPos(ptUnit);
		break;
	case 3:
		ptUnit->dwFlags0 |= CUNITFLAG_02;
		if (!GfxUnitHasOverlay(ptUnit, 70))
			GfxUnitAddOverlay(ptUnit, 70, 6, 8, 0, 0, 8, 0);
		break;
	case 0:
	case 1:
	case 2:
	case 4:
	case 6:
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		break;
	default:
#line 684
		D2ASSERT(0);
	}
}

void __fastcall ItemOnMode(DWORD dwMode, UNIT *ptUnit, DWORD dwArg3, DWORD dwNewMode)
{
	switch (dwMode)
	{
	case 2:
		UnitSetMode(ptUnit, dwNewMode);
		if (dwArg3)
			ptUnit->dwFlags0 |= CUNITFLAG_02;
		else
			ptUnit->dwFlags0 &= ~CUNITFLAG_02;
	}
}

static void __fastcall ItemChangeModeAndPage(UNIT *ptItem, WORD wX, WORD wY, int nMode, BOOL fRoom, BYTE bPage)
{
	DWORD hRoom;

#line 392
	D2ASSERT(ptItem);
	hRoom = 0;
	if (fRoom != FALSE)
	{
		if (wX != 0 || wY != 0)
			hRoom = UnitFindRoom(wX, wY);
	}
	ItemChangeMode(ptItem, hRoom, wX, wY, nMode, FALSE);
	ITEMSDataSetPage(ptItem, bPage);
}

static UNIT *__fastcall ItemCreateFromMessageEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo, WORD wX, WORD wY, BOOL fOwn)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	int nSize;

	nSize = ptCmd->bSize - 8;
	if (!ptInfo)
	{
		ITEMSUnpackBrief(ptCmd->abItem, nSize, FALSE, &tInfo);
		ptInfo = &tInfo;
	}
	hItem = UnitCreateById(ptCmd->dwId, ptInfo->dwClassId, wX, wY, UNIT_ITEM, ptInfo->bMode);
	ITEMSUnpackItem(hItem, ptCmd->abItem, nSize, FALSE, 0, ITEM_VERSION);
	if (ITEMSMaskFlags(ptInfo->dwFlags, 2))
	{
		ITEMSDataSetFlags(hItem, 2, 0);
#line 428
		if (fOwn && !ITEMSDataTestFlagsDebug(hItem, 16))
			MsgSendCommandDword(55, ptCmd->dwId);
	}
	return hItem;
}

static UNIT *__fastcall ItemCreateFromUnitMessageEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo, WORD wX, WORD wY, BOOL fOwn)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	int nSize;

	nSize = ptCmd->bSize - 13;
	if (!ptInfo)
	{
		ITEMSUnpackBrief(ptCmd->abItem, nSize, FALSE, &tInfo);
		ptInfo = &tInfo;
	}
	hItem = UnitCreateById(ptCmd->dwId, ptInfo->dwClassId, wX, wY, UNIT_ITEM, ptInfo->bMode);
	ITEMSUnpackItem(hItem, ptCmd->abItem, nSize, FALSE, 0, ITEM_VERSION);
	if (ITEMSMaskFlags(ptInfo->dwFlags, 2))
	{
		ITEMSDataSetFlags(hItem, 2, 0);
#line 460
		if (fOwn && !ITEMSDataTestFlagsDebug(hItem, 16))
			MsgSendCommandDword(55, ptCmd->dwId);
	}
	return hItem;
}

void __fastcall ItemOnSpawnEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	ITEMSTXT *ptItemStats;
	DWORD dwArg;
	DWORD dwInst;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, tInfo.wX, tInfo.wY, FALSE);
#line 718
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
#line 722
	if (hItem->dwMode == 3 && ITEMSDataTestFlagsDebug(hItem, 8192))
	{
		UnitSetMode(hItem, 5);
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		if (ptItemStats)
		{
			dwArg = sgtItemData.sgatItemSound[ptItemStats->sound].dwDelay;
			SoundInstCreateOrReuse(216, hItem, 0, 0, 0);
			dwInst = SoundInstCreateOrReuse(sgtItemData.sgatItemSound[ptItemStats->sound].dwSound, hItem, dwArg, 0, 0);
			SoundInstSetVolume(dwInst, 180);
		}
	}
}

void __fastcall ItemOnSpawnOnCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hInventory = UnitGetPlayer()->ptInventory;
	if (tInfo.bMode != 4)
		return;
	D2ASSERT(!UnitGetFromId(ptCmd->dwId, UNIT_ITEM));
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	D2ASSERT(hItem);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnDropEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hItem;
	UNIT *hCursorItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hPlayer = UnitGetPlayer();
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
	{
		hInventory = hPlayer->ptInventory;
		hCursorItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
		if (hCursorItem && hCursorItem == hItem)
		{
			INVENTORYSetCursorItem(hInventory, 0);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		}
		if (ITEMSMaskFlags(tInfo.dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, tInfo.wX, tInfo.wY, FALSE);
		}
	}
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, tInfo.wX, tInfo.wY, FALSE);
#line 793
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
	ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, 5, TRUE, tInfo.bPage);
}

static void __fastcall ItemRecountWornItems(UNIT *hUnit, BOOL fClampToMax)
{
	DWORD hInventory;
	DWORD hNode, hNext;
	UNIT *hItem;
	DWORD hSkill;
	int nLeft, nRight;
	int nLeftItem, nRightItem;

	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return;
	nLeft = -1;
	nRight = -1;
	nLeftItem = -1;
	nRightItem = -1;
	if (hUnit->eType == UNIT_PLAYER)
	{
		hSkill = UnitGetLeftSkill(hUnit);
		if (hSkill)
		{
			SkillsGetNodeItemData(hSkill, &nLeftItem, 0, 0, 0);
			nLeft = D2CommonSkillsGetNodeType(hSkill);
		}
		hSkill = UnitGetRightSkill(hUnit);
		if (hSkill)
		{
			SkillsGetNodeItemData(hSkill, &nRightItem, 0, 0, 0);
			nRight = D2CommonSkillsGetNodeType(hSkill);
		}
	}
	for (hNode = (DWORD)INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		if (INVENTORYNodeGetCategory(hNode) == 3 && D2CommonITEMSTestEffectsActive(hItem) || INVENTORYNodeGetCategory(hNode) == 1 && ITEMSTestCharmActive(hItem, hUnit))
		{
#line 512
			D2ASSERT(hItem);
			ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, FALSE);
		}
	}
	for (hNode = (DWORD)INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		if (INVENTORYNodeGetCategory(hNode) == 3 && D2CommonITEMSTestEffectsActive(hItem) || INVENTORYNodeGetCategory(hNode) == 1 && ITEMSTestCharmActive(hItem, hUnit))
		{
#line 530
			D2ASSERT(hItem);
			ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
			ItemDestroyStatList(hItem);
		}
	}
	if (fClampToMax)
		StatsUnitClampToMax(hUnit);
	if (hUnit->eType == UNIT_PLAYER)
	{
		if (nLeft != -1)
			SkillsCacheLeftSkillRaw((DWORD)hUnit, nLeft, nLeftItem);
		if (nRight != -1)
			SkillsCacheRightSkillRaw((DWORD)hUnit, nRight, nRightItem);
	}
}

static inline void ItemApplyGemMods(UNIT *hItem, UNIT *hUnit)
{
	ITEMSTXT *ptItemStats;
	DWORD ptGemMods;

#line 247
	D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	D2ASSERT(ptItemStats);
	ptGemMods = ItemTblsGetGem(ptItemStats->gemoffset);
	D2ASSERT(ptGemMods);
	ITEMSModsApply(2, 0, hItem, ptGemMods, D2CommonITEMSGemApplyType(hUnit), 0);
}

static inline void ItemApplyRuneMods(UNIT *hItem, UNIT *hUnit)
{
	ITEMSTXT *ptItemStats;
	DWORD ptGemMods;

#line 259
	D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
	D2ASSERT(ptItemStats);
	ptGemMods = ItemTblsGetGem(ptItemStats->gemoffset);
	D2ASSERT(ptGemMods);
	ITEMSModsApply(5, hUnit, hItem, ptGemMods, D2CommonITEMSGemApplyType(hUnit), 0);
	ITEMSCalculateRuneItemMods(hUnit, hItem, 0);
}

static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce)
{
	UNIT *hWeapon;
	BOOL fJoin;
	DWORD eUnitType;
	DWORD hInventory;

	if (!hUnit)
		return;
	if (D2CommonITEMSGetType(hItem) == 20)
		ItemApplyGemMods(hItem, hUnit);
	else if (D2CommonITEMSIsA(hItem, 74))
		ItemApplyRuneMods(hItem, hUnit);
	else
		ITEMSUpdateSet(hUnit, hItem, 0);
#line 274
	if (ITEMSDataTestFlagsDebug(hItem, 16384))
		return;
	eUnitType = hUnit->eType;
	if (eUnitType == UNIT_PLAYER)
	{
		hInventory = hUnit->ptInventory;
		hWeapon = (UNIT *)INVENTORYFindEquippedMatch(hInventory);
	}
	if (eUnitType == UNIT_PLAYER && UnitIsBarbarian(hUnit))
	{
		fJoin = TRUE;
		if (hWeapon && hItem != hWeapon && D2CommonITEMSIsA(hItem, 45))
			fJoin = FALSE;
#line 302
		if (!ITEMSDataTestFlagsDebug(hItem, 256) || fForce)
			StatsUnitApplyDye(hUnit, hItem, fJoin);
	}
#line 314
	else if (!ITEMSDataTestFlagsDebug(hItem, 256) || fForce)
		StatsUnitApplyDye(hUnit, hItem, 1);
	ItemSetStatLights(hUnit, (DWORD)hItem);
	SkillsUpdateItemSkills(hUnit, hItem, FALSE);
}

void __fastcall ItemOnGroundEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;
	UNIT *hPlayer;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwLoc;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
	{
		switch (hItem->dwMode)
		{
		case 0:
#line 840
			D2FATAL("[UnitItemPlaceItemGroundEx] This should never happen!\n");
			break;
		case 1:
			hPlayer = UnitGetPlayer();
#line 819
			D2ASSERT(hPlayer);
			hInventory = hPlayer->ptInventory;
			GfxPlayerRevive(hPlayer);
			INVENTORYOfferRemoveDelta(hInventory, hItem);
			GfxUnitSetTypeModesNotLoaded(hPlayer, UnitTestEquipSlotConflict(hPlayer, hItem));
			dwLoc = D2CommonITEMSGetCategory(hItem);
			INVENTORYGetEquipField(hPlayer, hInventory, &hItem, dwLoc);
			hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
			if (hRemove)
			{
				D2ASSERT(hRemove == hItem);
				INVENTORYClearLocSlot(hInventory, dwLoc);
				ItemRemoveStatsFromUnit(hRemove, hPlayer, FALSE, TRUE);
			}
			ItemRecountWornItems(hPlayer, TRUE);
			GfxUnitLoadSet(hPlayer, 0);
		}
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	}
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, tInfo.wX, tInfo.wY, FALSE);
#line 848
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
}

static void __fastcall ItemAddToInventoryGrid(WORD wX, WORD wY, BYTE bPage, UNIT *hOwner, UNIT *hItem)
{
	DWORD hInventory;
	DWORD dwGrid, dwY, dwX;
	ITEMSTXT *ptRow;

	D2CommonUnitSetX(hItem, wX);
	D2CommonUnitSetY(hItem, wY);
	hInventory = hOwner->ptInventory;
#line 862
	D2ASSERT(hInventory);
	if (!INVENTORYAddItem(hInventory, hItem, 1))
		return;

	if (!INVENTORYPlaceItemAt(hInventory, hItem, D2CommonUnitGetX(hItem), D2CommonUnitGetY(hItem), D2CommonUnitGetInvRecordIndex(hOwner, bPage), 1, bPage))
	{
#line 865
		ErrorManagerLog("sUnitItemInsertItemInvGridBase failed at %d in %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	if (hOwner == UnitGetPlayer())
	{
		if (bPage == 1)
			SoundInstCreateOrReuse(ItemGetSound(hItem), NULL, 0, 0, 0);
		else
		{
			INVENTORYSetCursorItem(hInventory, 0);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		}
	}
	if (hOwner == UnitGetPlayer() && bPage == 3)
	{
		ptRow = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		if (ptRow->code == 544502632 || ptRow->code == 540173937)
			UIInvStartCubeAnimation(ptRow->code);
	}
}

void __fastcall ItemOnToGridEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hItem;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hPlayer = UnitGetPlayer();
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
	{
		if (ITEMSMaskFlags(tInfo.dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 924
			D2ASSERT(hItem);
		}
		else
			ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, tInfo.bMode, FALSE, tInfo.bPage);
	}
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, TRUE);
	if (tInfo.bPage == 255)
	{
#line 938
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	ItemAddToInventoryGrid(tInfo.wX, tInfo.wY, tInfo.bPage, hPlayer, hItem);
	if (ITEMSTestCharmActive(hItem, hPlayer))
		ItemAddStatsToUnit(hItem, hPlayer, 0, FALSE);
	UISendMouseMove();
	ItemDestroyStatList(hItem);
	UINPCMenuOnGridItemPut(hItem->dwId);
}

void __fastcall ItemOnGridToCursorEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	BYTE bPage;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hOwner = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (!hItem)
	{
		if (tInfo.bPage == 1)
			UnitGetPlayer();
#line 991
		ErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	hInventory = hOwner->ptInventory;
#line 996
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
	if (!hRemove)
	{
		if (tInfo.bPage == 2 && hOwner == UnitGetPlayer())
			return;
#line 1010
		ErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s for item %s\n", __LINE__, D2_THIS_FILE, ((ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId))->name);
		return;
	}
	D2ASSERT(hRemove == hItem);
	bPage = D2CommonITEMSDataGetPage(hItem);
	dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, bPage);
	INVENTORYRemoveItemAt(hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (ITEMSTestCharmActive(hItem, hOwner))
		ItemRemoveStatsFromUnit(hItem, hOwner, FALSE, TRUE);
	if (!ITEMSMaskFlags(tInfo.dwFlags, 32))
	{
		if (ITEMSMaskFlags(tInfo.dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1032
			D2ASSERT(hItem);
		}
		else
			ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wX, tInfo.bMode, FALSE, tInfo.bPage);
		ITEMSDataSetPage(hItem, 255);
		INVENTORYSetCursorItem(hInventory, hItem);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		ItemDestroyStatList(hItem);
	}
	else
	{
		UnitDestroyById(hItem->dwId, UNIT_ITEM);
		if (hOwner == UnitGetPlayer())
		{
			if (tInfo.bPage == 1)
				SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
			else
				CursorSetHeldItem(NULL);
		}
	}
	if (hOwner == UnitGetPlayer())
		UINPCMenuOnGridItemLeft(hItem->dwId);
}

void __fastcall ItemOnWornItemsRecount(SCMD_40 *ptCmd, BOOL fClampToMax)
{
	UNIT *hUnit;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (hUnit)
		ItemRecountWornItems(hUnit, fClampToMax);
}

void __fastcall ItemOnWornItemsRetest(SCMD_40 *ptCmd)
{
	UNIT *hUnit;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (hUnit)
		ItemValidateWornItems(hUnit, ptCmd->bField02New);
}

static inline BOOL ItemTestQuiverWeapon(DWORD hInventory, UNIT *hItem)
{
	UNIT *hWeapon;

	if (!ITEMSGetQuiver(hItem))
		return TRUE;
	hWeapon = (UNIT *)INVENTORYGetLocSlot(hInventory, 4);
	if (hWeapon == hItem)
		hWeapon = (UNIT *)INVENTORYGetLocSlot(hInventory, 5);
	if (!hWeapon)
		return FALSE;
	return D2CommonITEMSIsA(hWeapon, ITEMSGetQuiver(hItem));
}

static inline void ItemDisableWorn(UNIT *hUnit, UNIT *hItem)
{
	DWORD dwLoc, dwMode;

	ITEMSDataSetFlags(hItem, 16384, 1);
	dwLoc = UnitTestEquipSlotConflict(hUnit, hItem);
	dwMode = hItem->dwMode;
	INVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
	if (dwMode == 1)
		ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, TRUE);
	GfxUnitSetTypeModesNotLoaded(hUnit, dwLoc);
}

static inline void ItemEnableWorn(UNIT *hUnit, UNIT *hItem)
{
	DWORD hInv;
	DWORD dwLoc, dwMode;
	BYTE bLoc;

	ITEMSDataSetFlags(hItem, 16384, 0);
	dwLoc = UnitTestEquipSlotConflict(hUnit, hItem);
	dwMode = hItem->dwMode;
	hInv = hUnit->ptInventory;
	bLoc = D2CommonITEMSGetCategory(hItem);
	if (bLoc != 11 && bLoc != 12)
	{
		INVENTORYOfferRemoveDelta(hInv, hItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, dwLoc);
		if (dwMode == 1 && !StatsTestModifying(hItem))
			ItemAddStatsToUnit(hItem, hUnit, 0, TRUE);
		INVENTORYOfferAddDelta(hInv, hItem);
	}
}

static void __fastcall ItemValidateWornItems(UNIT *hUnit, DWORD dwArg)
{
	DWORD afRemoved[11];
	DWORD hInventory, hInv;
	DWORD hNode, hNext;
	DWORD hSkill;
	UNIT *hItem;
	DWORD dwLoc, dwMode, dwCategory;
	DWORD dwLeft, dwRight;
	int nLeftItem, nRightItem;
	int nUsed;
	BOOL fChanged;
	int nChanged;
	int nLife, nMana, nStamina;
	int nMax;
	int i;
	BYTE bLoc;

	fChanged = FALSE;
	nUsed = 0;
	if (hUnit->eType != UNIT_PLAYER)
		return;
	if (hUnit != UnitGetPlayer())
		return;
	hInventory = hUnit->ptInventory;
	if (!hInventory)
		return;
	nLife = StatsUnitGetValue(hUnit, 6);
	nMana = StatsUnitGetValue(hUnit, 8);
	nStamina = StatsUnitGetValue(hUnit, 10);
	nLeftItem = -1;
	nRightItem = -1;
	hSkill = UnitGetLeftSkill(hUnit);
	if (hSkill)
	{
		nLeftItem = SkillsGetNodeItemId(hSkill);
		dwLeft = D2CommonSkillsGetNodeType(hSkill);
		if (hSkill == UnitGetSkillThirdCached(hUnit))
			nUsed = 1;
	}
	else
		dwLeft = 0;
	hSkill = UnitGetRightSkill(hUnit);
	if (hSkill)
	{
		nRightItem = SkillsGetNodeItemId(hSkill);
		dwRight = D2CommonSkillsGetNodeType(hSkill);
		if (hSkill == UnitGetSkillThirdCached(hUnit))
			nUsed = 2;
	}
	else
		dwRight = 0;
	for (i = 0; i < 11; i++)
	{
		afRemoved[i] = 0;
		hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, i);
#line 1202
		if (hItem && !ITEMSDataTestFlagsDebug(hItem, 256)
#line 1204
			&& !ITEMSDataTestFlagsDebug(hItem, 16384))
		{
			afRemoved[i] = 1;
			ItemDisableWorn(hUnit, hItem);
		}
	}
	do
	{
		nChanged = 0;
		for (i = 0; i < 11; i++)
		{
			hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, i);
#line 1227
			if (hItem && !ITEMSDataTestFlagsDebug(hItem, 256)
#line 1229
				&& ITEMSDataTestFlagsDebug(hItem, 16384) && D2CommonITEMSTestFitsInventorySpace2(hItem, hUnit, dwArg, 0, 0, 0) && ItemTestQuiverWeapon(hInventory, hItem))
			{
				if (!afRemoved[i])
					fChanged = TRUE;
				else
					afRemoved[i] = 0;
				ItemEnableWorn(hUnit, hItem);
				nChanged++;
			}
		}
	}
	while (nChanged);
	for (i = 0; i < 11; i++)
	{
		hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, i);
#line 1276
		if (hItem && ITEMSDataGetModType(hItem) == 5 && !ITEMSDataTestFlagsDebug(hItem, 256)
			&& !ITEMSDataTestFlagsDebug(hItem, 16384))
			ITEMSUpdateSet(hUnit, hItem, 0);
	}
	hNext = (DWORD)INVENTORYGetCategoryListHead(hInventory);
	while (hNext)
	{
		hNode = hNext;
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		dwCategory = INVENTORYNodeGetCategory(hNode);
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
#line 1294
		if (dwCategory == 4 || ITEMSDataTestFlagsDebug(hItem, 256))
			continue;
		if (D2CommonITEMSTestFitsInventorySpace2(hItem, hUnit, dwArg, 0, 0, 0) && ItemTestQuiverWeapon(hInventory, hItem))
		{
#line 1312
			if (ITEMSDataTestFlagsDebug(hItem, 16384))
			{
				ItemEnableWorn(hUnit, hItem);
			}
		}
#line 1321
		else if (!ITEMSDataTestFlagsDebug(hItem, 16384))
		{
			ItemDisableWorn(hUnit, hItem);
		}
	}
	nMax = StatsUnitCalcMaxHp(hUnit);
	if (nLife >= nMax)
		nLife = nMax;
	nMax = StatsUnitCalcMaxMana(hUnit);
	if (nMana >= nMax)
		nMana = nMax;
	nMax = StatsUnitCalcMaxStamina(hUnit);
	if (nStamina >= nMax)
		nStamina = nMax;
	StatsUnitSetValue(hUnit, 6, nLife);
	StatsUnitSetValue(hUnit, 8, nMana);
	StatsUnitSetValue(hUnit, 10, nStamina);
	if (dwLeft)
	{
		hSkill = SkillsFindByKeyRaw((DWORD)hUnit, dwLeft, nLeftItem);
		if (hSkill && hSkill != UnitGetLeftSkill(hUnit))
		{
			switch (SkillsTestUsable(hUnit, hSkill))
			{
			case 2:
			case 7:
				break;
			default:
				SkillsCacheLeftSkillRaw((DWORD)hUnit, dwLeft, nLeftItem);
				if (nUsed == 1)
					UnitSetSkillThirdCached(hUnit, hSkill);
			}
		}
	}
	if (dwRight)
	{
		hSkill = SkillsFindByKeyRaw((DWORD)hUnit, dwRight, nRightItem);
		if (hSkill && hSkill != UnitGetRightSkill(hUnit))
		{
			switch (SkillsTestUsable(hUnit, hSkill))
			{
			case 2:
			case 7:
				break;
			default:
				SkillsCacheRightSkillRaw((DWORD)hUnit, dwRight, nRightItem);
				if (nUsed == 2)
					UnitSetSkillThirdCached(hUnit, hSkill);
			}
		}
	}
	for (i = 0; i < 11; i++)
	{
		if (afRemoved[i])
		{
			fChanged = TRUE;
			break;
		}
	}
	if (fChanged)
	{
		GfxPlayerRevive(hUnit);
		GfxUnitLoadSet(hUnit, 0);
	}
}

void __fastcall ItemRetestWornItems(UNIT *hUnit)
{
	ItemValidateWornItems(hUnit, 0);
}

static inline void __fastcall ItemSetWeaponClass(UNIT *hItem, BYTE bPlace)
{
	WORD wClass;

	wClass = ITEMSGetWClassIndex(hItem);
	if (bPlace == 4)
		sgwRArmClass = wClass;
	else if (bPlace == 5)
		sgwLArmClass = wClass;
}

BOOL ItemForceToBodyLoc(DWORD hInventory, UNIT *hItem, int nLoc)
{
	if (!hItem)
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to insert null item into unit's body location!");
		return FALSE;
	}
	if (INVENTORYGetLocSlot(hInventory, nLoc))
	{
		INVENTORYClearLocSlot(hInventory, nLoc);
		ErrorManagerLog("[INVENTORY ERROR] Forced an item into unit's body location!");
	}
	if (!INVENTORYSetLocSlot(hInventory, hItem, nLoc))
	{
		ErrorManagerLog("[INVENTORY ERROR] Unable to insert item into unit's body location!");
		return FALSE;
	}
	return TRUE;
}

void __fastcall ItemOnToBodyLocEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hHandItem;
	DWORD hInventory;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hHandItem)
	{
		if (ITEMSMaskFlags(tInfo.dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1486
			D2ASSERT(hHandItem);
		}
		else
			ItemChangeModeAndPage(hHandItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	}
	else
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, hOwner == hPlayer);
	ITEMSSetCategory(hHandItem, tInfo.bCategory);
	hInventory = hOwner->ptInventory;
#line 1501
	D2ASSERT(hInventory);
	nCategory = 3;
	if (tInfo.bCategory == 11 || tInfo.bCategory == 12)
		nCategory = 4;
	if (!INVENTORYAddItem(hInventory, hHandItem, nCategory))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hHandItem, tInfo.bCategory))
		return;
	GfxPlayerRevive(hOwner);
	if (nCategory == 3)
		INVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->bLook == 0 || ptCmd->bLook == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->bLook);
		GfxUnitLoadSet(hOwner, 0);
		if (hOwner == hPlayer)
		{
			ItemSetWeaponClass(hHandItem, tInfo.bCategory);
			if (!ITEMSMaskFlags(tInfo.dwFlags, 8))
			{
				INVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
			}
		}
		if (tInfo.bCategory < 11)
			ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner, TRUE);
		ItemValidateWornItems(hOwner, 0);
		UISendMouseMove();
	}
	else
	{
#line 1548
		D2ASSERT(0);
	}
	ItemDestroyStatList(hHandItem);
	UINPCMenuOnBodyItemPut(hHandItem->dwId);
}

void __fastcall ItemOnSwapHandsEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hOpposite;
	UNIT *hRemove;
	UNIT *hHandItem;
	DWORD hInventory;
	int nOpposite;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	nOpposite = tInfo.bCategory == 5 ? 4 : 5;
	hInventory = hOwner->ptInventory;
	hOpposite = (UNIT *)INVENTORYGetLocSlot(hInventory, nOpposite);
#line 1574
	D2ASSERT(hOpposite);
	GfxPlayerRevive(hOwner);
	INVENTORYOfferRemoveDelta(hInventory, hOpposite);
	GfxUnitSetTypeModesNotLoaded(hOwner, UnitTestEquipSlotConflict(hOwner, hOpposite));
	INVENTORYGetEquipField(hOwner, hInventory, &hOpposite, nOpposite);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hOpposite);
#line 1581
	D2ASSERT(hRemove && hRemove == hOpposite);
	ItemRemoveStatsFromUnit(hRemove, hOwner, 0, 1);
	INVENTORYClearLocSlot(hInventory, nOpposite);
	GfxUnitLoadSet(hOwner, 0);
	if (hOwner == hPlayer)
	{
		UIInvClearDescAndSelection();
		if (tInfo.bCategory == 4)
			sgwRArmClass = 0;
		else if (tInfo.bCategory == 5)
			sgwLArmClass = 0;
		ItemChangeModeAndPage(hOpposite, 0, 0, 4, FALSE, tInfo.bPage);
		ITEMSSetCategory(hOpposite, 0);
		INVENTORYSetCursorItem(hInventory, hOpposite);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	}
	ItemDestroyStatList(hOpposite);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hHandItem)
	{
		if (ITEMSMaskFlags(tInfo.dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
			hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1617
			D2ASSERT(hHandItem);
		}
		else
			ItemChangeModeAndPage(hHandItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	}
	else
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	ITEMSSetCategory(hHandItem, tInfo.bCategory);
	nCategory = 3;
	if (tInfo.bCategory == 11 || tInfo.bCategory == 12)
		nCategory = 4;
	if (!INVENTORYAddItem(hInventory, hHandItem, nCategory))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hHandItem, tInfo.bCategory))
		return;
	INVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->bLook == 0 || ptCmd->bLook == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->bLook);
		GfxUnitLoadSet(hOwner, 0);
		ItemSetWeaponClass(hHandItem, tInfo.bCategory);
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner, TRUE);
		ItemValidateWornItems(hOwner, 1);
		UISendMouseMove();
	}
	else
	{
#line 1656
		D2ASSERT(0);
	}
	ItemDestroyStatList(hHandItem);
}

void __fastcall ItemOnBodyLocToCursorEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	UNIT *hVerify;
	DWORD hInventory;
	BOOL fCursor;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	hInventory = hUnit->ptInventory;
#line 1679
	D2ASSERT(hInventory);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, tInfo.bCategory);
	if (!hItem)
		return;
	GfxPlayerRevive(hUnit);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	INVENTORYGetEquipField(hUnit, hInventory, &hItem, tInfo.bCategory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 1690
	D2ASSERT(hRemove);
	D2ASSERT(hRemove == hItem);
	INVENTORYClearLocSlot(hInventory, tInfo.bCategory);
	ITEMSUpdateSet(hUnit, hRemove, 1);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	ItemRecountWornItems(hUnit, TRUE);
	GfxUnitLoadSet(hUnit, 0);
	fCursor = FALSE;
	if (hUnit == hPlayer)
	{
		UINPCMenuOnBodyItemLeft(hItem->dwId);
		UIInvClearDescAndSelection();
		if (tInfo.bCategory == 4)
			sgwRArmClass = 0;
		else if (tInfo.bCategory == 5)
			sgwLArmClass = 0;
		if (!ITEMSMaskFlags(tInfo.dwFlags, 32))
		{
			if (ITEMSMaskFlags(tInfo.dwFlags, 1))
			{
				UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
				hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1716
				D2ASSERT(hItem);
			}
			else
				ItemChangeModeAndPage(hItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
			ITEMSSetCategory(hItem, 0);
			INVENTORYSetCursorItem(hInventory, hItem);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
			ItemRecountWornItems(hUnit, TRUE);
			ItemValidateWornItems(hUnit, 1);
			fCursor = TRUE;
		}
	}
	else
	{
		hVerify = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 1735
		D2ASSERT(hVerify == hRemove);
	}
	if (!fCursor)
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	else if (hItem)
		ItemDestroyStatList(hItem);
}

static inline void ItemCmdBodyLocPutOnEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nCategory;

	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 1753
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (ITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 1760
		D2ASSERT(hHandItem);
	}
	else
		ItemChangeModeAndPage(hHandItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	ITEMSSetCategory(hHandItem, ptInfo->bCategory);
	hInventory = hUnit->ptInventory;
#line 1767
	D2ASSERT(hInventory);
	nCategory = 3;
	if (ptInfo->bCategory == 11 || ptInfo->bCategory == 12)
		nCategory = 4;
	if (!INVENTORYAddItem(hInventory, hHandItem, nCategory))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hHandItem, ptInfo->bCategory))
		return;
	GfxPlayerRevive(hUnit);
	INVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hUnit, 0);
	ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	ItemRecountWornItems(hUnit, TRUE);
	ItemValidateWornItems(hUnit, 0);
	ItemSetWeaponClass(hHandItem, ptInfo->bCategory);
	GfxUnitLoadSet(hUnit, 0);
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

static inline void __fastcall ItemCmdBodyLocToCursorEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;

	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 1807
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
	D2ASSERT(hInventory);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, ptInfo->bCategory);
	GfxPlayerRevive(hUnit);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	INVENTORYGetEquipField(hUnit, hInventory, &hItem, ptInfo->bCategory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 1817
	D2ASSERT(hRemove);
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	INVENTORYClearLocSlot(hInventory, ptInfo->bCategory);
	if (ITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 1832
			D2ASSERT(hItem);
		}
	}
	else
		ItemChangeModeAndPage(hItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	if (hUnit != UnitGetPlayer())
		return;
	UIInvClearDescAndSelection();
	ITEMSSetCategory(hItem, 0);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBodyLocCursorEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	if (ITEMSMaskFlags(tInfo.dwFlags, 64))
		ItemCmdBodyLocPutOnEx(ptCmd, &tInfo);
	else if (ITEMSMaskFlags(tInfo.dwFlags, 128))
		ItemCmdBodyLocToCursorEx(ptCmd, &tInfo);
}

static void __fastcall ItemDestroyWornItem(UNIT *hUnit, UNIT *hItem)
{
	UNIT *hRemove;
	DWORD hInventory;
	int nLoc;

	hInventory = hUnit->ptInventory;
	nLoc = D2CommonITEMSGetCategory(hItem);
	if (nLoc == 4 || nLoc == 5)
	{
		INVENTORYOfferRemoveDelta(hInventory, hItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, UnitTestEquipSlotConflict(hUnit, hItem));
		INVENTORYGetEquipField(hUnit, hInventory, &hItem, nLoc);
	}
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 1892
	D2ASSERT(hRemove);
	D2ASSERT(hRemove == hItem);
	if (nLoc == 4 || nLoc == 5)
		ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	INVENTORYClearLocSlot(hInventory, nLoc);
	UnitDestroyById(hItem->dwId, hItem->eType);
}

static inline void ItemCmdBodyLocReplaceEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;
	int nCategory;

	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 1911
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 1914
	D2ASSERT(hInventory);
#line 1916
	D2ASSERT(ITEMSTestFlags(ptInfo->dwFlags, ITEM_FLAG_RECREATE));
	GfxPlayerRevive(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
		ItemDestroyWornItem(hUnit, hItem);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, ptInfo->bCategory);
	if (hItem)
		ItemDestroyWornItem(hUnit, hItem);
	hItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 1932
	D2ASSERT(hItem);
	ITEMSSetCategory(hItem, ptInfo->bCategory);
	nCategory = 3;
	if (ptInfo->bCategory == 11 || ptInfo->bCategory == 12)
		nCategory = 4;
	if (!INVENTORYAddItem(hInventory, hItem, nCategory))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!INVENTORYSetLocSlot(hInventory, hItem, ptInfo->bCategory))
		return;
	if (ptInfo->bCategory != 4 && ptInfo->bCategory != 5)
	{
		ItemRecountWornItems(hUnit, TRUE);
		ItemValidateWornItems(hUnit, 0);
	}
	else
	{
		INVENTORYOfferAddDelta(hInventory, hItem);
		GfxUnitSetAllModesLoaded(hUnit, 0);
		ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
		ItemRecountWornItems(hUnit, TRUE);
		ItemValidateWornItems(hUnit, 0);
		ItemSetWeaponClass(hItem, ptInfo->bCategory);
		GfxUnitLoadSet(hUnit, 0);
	}
	UISendMouseMove();
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBodyLocReplaceEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	ItemCmdBodyLocReplaceEx(ptCmd, &tInfo);
}

void __fastcall ItemOnStatEmptyCursorEx(SCMD_ITEMEX *ptCmd)
{
	UNIT *hItem;
	UNIT *hUnit;
	UNIT *hCursor;
	DWORD hInventory;
	int nSize;

	nSize = ptCmd->bSize - 8;
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	ITEMSUnpackItem(hItem, ptCmd->abItem, nSize, FALSE, 0, ITEM_VERSION);
	hUnit = UnitGetPlayer();
#line 2004
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 2007
	D2ASSERT(hInventory);
	if (!ITEMSMaskFlags(ITEMSDataGetFlags(hItem), 8))
	{
		INVENTORYSetCursorItem(hInventory, 0);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	}
	hCursor = (UNIT *)INVENTORYGetCursorItem(hInventory);
	if (hCursor)
		ItemDestroyStatList(hCursor);
}

void __fastcall ItemOnTradeUnitItemEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;
	DWORD dwOld;
	DWORD dwNpc;
	DWORD dwGrid;
	DWORD dwOut1, dwOut2;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	if (tInfo.bPage == 255)
	{
		ErrorManagerLog("Invalid bpage in file %s\n", D2_THIS_FILE);
		return;
	}
	if (!UINPCMenuGetActiveId(&dwNpc))
		return;
	hUnit = UnitGetFromId(dwNpc, UNIT_MONSTER);
	if (!hUnit)
		return;
	hInventory = hUnit->ptInventory;
	if (!hInventory)
	{
#line 2056
		ErrorManagerLog("NULL inventory Error at line %d of file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (ptCmd->bAction == 12)
	{
		if (!hItem)
			return;
		if (UINPCMenuTestStateSet())
			UIInvClearDescAndSelection();
		else
		{
#line 2072
			ErrorManagerLog("got delete while no menu active at line %d of file %s\n", __LINE__, D2_THIS_FILE);
		}
		if (!INVENTORYRemoveItem(hInventory, hItem))
		{
#line 2089
			ErrorManagerLog("NULL hRemove Error of item %x at line %d of file %s\n", hItem, __LINE__, D2_THIS_FILE);
			return;
		}
		BYTE bPage = D2CommonITEMSDataGetPage(hItem);
		if (bPage == 255)
		{
#line 2096
			ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
			return;
		}
		dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, bPage);
		INVENTORYRemoveItemAt(hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, bPage);
		UISendMouseMove();
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		UINPCMenuOnNpcItemRemoved(ptCmd->dwId);
		return;
	}
	if (tInfo.bPage == 255)
	{
#line 2109
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
	}
	else
	{
		if (!hItem)
		{
			hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
			ITEMSDataSetPage(hItem, tInfo.bPage);
		}
		else
		{
			dwOld = INVENTORYTestHasItem(hInventory, hItem);
			if (ITEMSMaskFlags(tInfo.dwFlags, 1))
			{
				UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
				hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
				if (!hItem)
				{
#line 2131
					ErrorManagerLog("NULL Error %d at line %d of file %s\n", dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
				if (tInfo.bPage != D2CommonITEMSDataGetPage(hItem))
				{
					ErrorManagerLog(" Add Error page conflict %d:%d  %dat line %d of file %s\n", tInfo.bPage, D2CommonITEMSDataGetPage(hItem), dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
			}
			else
				ItemChangeModeAndPage(hItem, 0, 0, 0, FALSE, tInfo.bPage);
		}
		ITEMSDataSetPage(hItem, tInfo.bPage);
		if (!INVENTORYTestPlaceAt(hInventory, hItem, tInfo.wX, tInfo.wY, D2CommonUnitGetInvRecordIndex(hUnit, tInfo.bPage), &dwOut1, &dwOut2, tInfo.bPage))
			return;
		ItemAddToInventoryGrid(tInfo.wX, tInfo.wY, tInfo.bPage, hUnit, hItem);
		UINPCMenuSetTradePageRefresh(hUnit);
		ItemDestroyStatList(hItem);
	}
}

static inline void ItemCmdGridToCursorEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 2228
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	bPage = D2CommonITEMSDataGetPage(hItem);
	hInventory = hUnit->ptInventory;
#line 2233
	D2ASSERT(hInventory);
	if (ITEMSTestCharmActive(hItem, hUnit))
		ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, TRUE);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 2241
	D2ASSERT(hRemove);
	D2ASSERT(hRemove == hItem);
	dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, bPage);
	INVENTORYRemoveItemAt(hInventory, ptInfo->wX, ptInfo->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (ITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hItem = ItemCreateFromMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 2252
		D2ASSERT(hItem);
	}
	else
		ItemChangeModeAndPage(hItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

static void __fastcall ItemCmdCursorToGridEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 2174
	D2ASSERT(hUnit);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (ITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 2182
		D2ASSERT(hHandItem);
	}
	else
		ItemChangeModeAndPage(hHandItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	hInventory = hUnit->ptInventory;
#line 2190
	D2ASSERT(hInventory);
	D2CommonUnitSetX(hHandItem, ptInfo->wX);
	D2CommonUnitSetY(hHandItem, ptInfo->wY);
	if (!INVENTORYAddItem(hInventory, hHandItem, 1))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	bPage = D2CommonITEMSDataGetPage(hHandItem);
	if (ptInfo->bPage == 255)
	{
#line 2203
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	if (!INVENTORYPlaceItemAt(hInventory, hHandItem, D2CommonUnitGetX(hHandItem), D2CommonUnitGetY(hHandItem), D2CommonUnitGetInvRecordIndex(hUnit, bPage), 1, bPage))
	{
		D2ASSERT(0);
	}
	if (ITEMSTestCharmActive(hHandItem, hUnit))
		ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

void __fastcall ItemOnGridCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hItem;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 2277
	D2ASSERT(hItem);
	if (hItem->dwMode == 0)
		ItemCmdGridToCursorEx(ptCmd, &tInfo);
	else if (hItem->dwMode == 4)
		ItemCmdCursorToGridEx(ptCmd, &tInfo);
}

void __fastcall ItemOnToBeltEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 2300
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
		ItemChangeModeAndPage(hItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, TRUE);
	D2CommonUnitSetX(hItem, tInfo.wX);
	D2CommonUnitSetY(hItem, tInfo.wY);
	hInventory = hUnit->ptInventory;
#line 2316
	D2ASSERT(hInventory);
	if (INVENTORYAddItem(hInventory, hItem, 2))
		INVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem));
	if (ITEMSTestCharmActive(hItem, hUnit))
		ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
	if (tInfo.dwFlags & 1024)
		ITEMSDataSetFlags(hItem, 1024, 1);
	INVENTORYSetCursorItem(hInventory, 0);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hItem), 1);
	UISendMouseMove();
	ItemDestroyStatList(hItem);
	UINPCMenuOnBeltItemPut(hItem->dwId);
}

void __fastcall ItemOnBeltToCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hBeltItem;
	UNIT *hRemove;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 2361
	D2ASSERT(hUnit);
	hBeltItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	hInventory = hUnit->ptInventory;
#line 2366
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBeltItem);
	if (!hRemove)
		return;
#line 2375
	D2ASSERT(hRemove == hBeltItem);
	INVENTORYClearBeltSlot(hInventory, tInfo.wX);
	UIPanelResetBeltHover();
	UIPanelSetBeltBoxHasItem(tInfo.wX, 0);
	if (ITEMSTestCharmActive(hBeltItem, hUnit))
		ItemRemoveStatsFromUnit(hBeltItem, hUnit, FALSE, TRUE);
	if (!ITEMSMaskFlags(tInfo.dwFlags, 32))
	{
		ItemChangeModeAndPage(hBeltItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
		INVENTORYSetCursorItem(hInventory, hBeltItem);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		ItemDestroyStatList(hBeltItem);
		return;
	}
	UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	CursorSetHeldItem(NULL);
}

static __inline void ItemCmdCursorToBeltEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 2407
	D2ASSERT(hUnit);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 2410
	D2ASSERT(hHandItem);
	bPage = ptInfo->bPage;
	nMode = ptInfo->bMode;
	ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	hInventory = hUnit->ptInventory;
	D2ASSERT(hInventory);
	D2CommonUnitSetX(hHandItem, ptInfo->wX);
	D2CommonUnitSetY(hHandItem, ptInfo->wY);
	if (D2CommonITEMSIsA(hHandItem, 13))
		ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	if (INVENTORYAddItem(hInventory, hHandItem, 2))
	{
		if (!INVENTORYPlaceBeltItem(hInventory, hHandItem, D2CommonUnitGetX(hHandItem)))
		{
#line 2428
			D2ASSERT(0);
		}
	}
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

static inline void ItemCmdBeltToCursorEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 2443
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 2446
	D2ASSERT(hItem);
	hInventory = hUnit->ptInventory;
#line 2449
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
	D2ASSERT(hRemove);
	D2ASSERT(hRemove == hItem);
	if (ITEMSTestCharmActive(hItem, hUnit))
		ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, TRUE);
	INVENTORYClearBeltSlot(hInventory, ptInfo->wX);
	bPage = ptInfo->bPage;
	nMode = ptInfo->bMode;
	ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBeltCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	DWORD dwMode;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	dwMode = UnitGetFromId(ptCmd->dwId, UNIT_ITEM)->dwMode;
	if (dwMode == 2)
		ItemCmdBeltToCursorEx(ptCmd, &tInfo);
	else if (dwMode == 4)
		ItemCmdCursorToBeltEx(ptCmd, &tInfo);
}

DWORD __fastcall ItemGetSound(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 2496
	D2ASSERT(ptItemStats);
	if (!((WORD)ptItemStats->sound >= sgtItemData.sgawNumItemSounds[0])) {
		return sgtItemData.sgatItemSound[ptItemStats->sound].dwSound; }
	return 0;
}

DWORD __fastcall ItemGetSoundRemapped(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD dwSound;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 2510
	D2ASSERT(ptItemStats);
	if (!((WORD)ptItemStats->sound >= sgtItemData.sgawNumItemSounds[0])) {
		dwSound = sgtItemData.sgatItemSound[ptItemStats->sound].dwSound;
		if (dwSound == 237)
			return 238;
		return dwSound != 240 ? dwSound : 0; }
	return 0;
}

DWORD __fastcall ItemSetWeaponClassesNone(void)
{
	sgwRArmClass = 0;
	sgwLArmClass = 0;
	return 0;
}

void __fastcall ItemOnStat(SCMD_37 *ptCmd)
{
	UNIT *hItem;
	DWORD hList;
	UNIT *hPlayer;
	DWORD hNode;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hItem)
		return;
	if (ptCmd->bStat >= 204 && ptCmd->bStat <= 213)
	{
		hList = StatsGetListWithStateOrFlag(hItem, 0, 64);
		if (hList)
		{
			StatsListSetValueB(hList, ptCmd->bStat, ptCmd->dwValue);
			hPlayer = UnitGetPlayer();
			if (hPlayer && hItem->dwMode == 1 && hPlayer->ptInventory)
			{
				hNode = D2CommonINVENTORYListFindNode(hPlayer->ptInventory, hItem);
				if (hNode && INVENTORYNodeGetCategory(hNode) == 3)
					SkillsUpdateItemSkills(UnitGetPlayer(), hItem, FALSE);
			}
		}
	}
	else
	{
		if (ptCmd->bGate == 1)
			StatsUnitSetValue(hItem, ptCmd->bStat, ptCmd->dwValue);
		if (UnitGetPlayer())
			ItemValidateWornItems(UnitGetPlayer(), 0);
	}
}

void __fastcall ItemOnCursorFlag(SCMD_38 *ptCmd)
{
	UNIT *hItem;
	DWORD i;

	if (ptCmd->wSkillId != 65535)
	{
		for (i = 0; i < sgtItemData.sgn1010e868[0]; i++)
		{
			if (ptCmd->bSpellIcon == sgtItemData.sgadw1010e860[i] && !UIGetStateUnchecked(1))
			{
				UIChangeState(1, 0, 0);
				break;
			}
		}
		hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2614
		D2ASSERT(hItem);
		CursorSetBuySellItem(hItem, ptCmd->bSpellIcon);
		return;
	}
	if (ptCmd->bSpellIcon == 255)
	{
		hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
		if (hItem)
		{
			ITEMSDataSetFlags(hItem, 4, 0);
			ItemDestroyStatList(hItem);
		}
		CursorSetHeldItem(NULL);
		return;
	}
	for (i = 0; i < sgtItemData.sgn1010e868[0]; i++)
	{
		if (ptCmd->bSpellIcon == sgtItemData.sgadw1010e860[i] && !UIGetStateUnchecked(1))
			UIChangeState(1, 0, 0);
	}
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2634
	D2ASSERT(hItem);
	ITEMSDataSetFlags(hItem, 4, 1);
	CursorSetBuySellItem(hItem, ptCmd->bSpellIcon);
}

void __fastcall ItemOnFlag(SCMD_39 *ptCmd)
{
	UNIT *hItem;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2647
	D2ASSERT(hItem);
	ITEMSDataSetFlags(hItem, ptCmd->dwMask, ptCmd->dwSet);
}

void __fastcall ItemOnBodyLocToGridEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 2663
	D2ASSERT(hUnit);
	dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, 0);
	hInventory = hUnit->ptInventory;
#line 2668
	D2ASSERT(hInventory);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, tInfo.bCategory);
	D2ASSERT(hItem);
	GfxPlayerRevive(hUnit);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	INVENTORYGetEquipField(hUnit, hInventory, &hItem, tInfo.bCategory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
	D2ASSERT(hRemove);
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	ItemDestroyStatList(hRemove);
	INVENTORYClearLocSlot(hInventory, tInfo.bCategory);
	GfxUnitLoadSet(hUnit, 0);
	if (ITEMSMaskFlags(tInfo.dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 2692
			D2ASSERT(hItem);
		}
	}
	else
		ItemChangeModeAndPage(hItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	if (hUnit != UnitGetPlayer())
		return;
	UIInvClearDescAndSelection();
	if (tInfo.bCategory == 4)
		sgwRArmClass = 0;
	else if (tInfo.bCategory == 5)
		sgwLArmClass = 0;
	if (INVENTORYPlaceItemAt(hInventory, hItem, tInfo.wX, tInfo.wY, dwGrid, 1, 0))
	{
		if (INVENTORYAddItem(hInventory, hItem, 1))
		{
			ITEMSSetCategory(hItem, 0);
			INVENTORYSetCursorItem(hInventory, 0);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		}
		else
		{
			ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
			return;
		}
	}
	else
	{
#line 2724
		D2WARNMSG("Unable to insert item in grid");
	}
	ItemRecountWornItems(hUnit, TRUE);
	ItemValidateWornItems(hUnit, 0);
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnCursorItemFree(SCMD_3B *ptCmd)
{
	UNIT *hUnit;
	UNIT *hCursor;
	DWORD hInventory;
	DWORD dwId;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	D2ASSERT(hUnit);
	if (hUnit != UnitGetPlayer())
		return;
	hInventory = hUnit->ptInventory;
	hCursor = (UNIT *)INVENTORYGetCursorItem(hInventory);
	if (!hCursor)
		return;
	dwId = hCursor->dwId;
	INVENTORYSetCursorItem(hInventory, 0);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	UnitDestroyById(dwId, hCursor->eType);
	UINPCMenuOnCursorItemFreed(dwId);
}

void __fastcall ItemOnToCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 2765
	D2ASSERT(hUnit);
	if (UnitGetFromId(ptCmd->dwId, UNIT_ITEM))
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	hInventory = hUnit->ptInventory;
#line 2772
	D2ASSERT(hInventory);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
}

void __fastcall ItemOnToSocketEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;
	DWORD hCtrlInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
	if (!hUnit)
		return;
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
		ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, tInfo.bMode, FALSE, tInfo.bPage);
	else
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	hInventory = hUnit->ptInventory;
#line 2805
	D2ASSERT(hInventory);
	if (INVENTORYAddItem(hInventory, hItem, 1))
	{
		if (!ITEMSMaskFlags(tInfo.dwFlags, 8))
		{
			hCtrlInventory = UnitGetPlayer()->ptInventory;
			D2ASSERT(hCtrlInventory);
			INVENTORYSetCursorItem(hCtrlInventory, 0);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hCtrlInventory));
		}
		ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
		StatsUnitRebuildExport(hItem, hUnit);
	}
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnGridToBodyLocEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hUnit;
	UNIT *hGridItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 2866
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 2869
	D2ASSERT(hInventory);
	hGridItem = NULL;
	if (hUnit == hPlayer)
	{
		hGridItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 2875
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
		D2ASSERT(hGridItem == hRemove);
		dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, 0);
		INVENTORYRemoveItemAt(hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, 0);
		UIInvClearDescAndSelection();
		UISendMouseMove();
	}
	if (ITEMSMaskFlags(tInfo.dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hGridItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
		D2ASSERT(hGridItem);
	}
	else if (!hGridItem)
	{
		hGridItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 2893
		D2ASSERT(hGridItem);
	}
	else
		ItemChangeModeAndPage(hGridItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	ITEMSSetCategory(hGridItem, tInfo.bCategory);
	nCategory = 3;
	if (tInfo.bCategory == 11 || tInfo.bCategory == 12)
		nCategory = 4;
	if (!INVENTORYAddItem(hInventory, hGridItem, nCategory))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hGridItem, tInfo.bCategory))
		return;
	GfxPlayerRevive(hUnit);
	INVENTORYOfferAddDelta(hInventory, hGridItem);
	GfxUnitLoadSet(hUnit, 0);
	ItemAddStatsToUnit(hGridItem, hUnit, 0, FALSE);
	ItemRecountWornItems(hUnit, TRUE);
	ItemValidateWornItems(hUnit, 1);
	ItemDestroyStatList(hGridItem);
}

DWORD __fastcall ItemCalcFourIfListed(DWORD dwValue)
{
	DWORD i;

	for (i = 0; i < sgtItemData.sgn1010e880[0]; i++)
		if (dwValue == sgtItemData.sgadw1010e86c[i])
			return 4;
	return 3;
}

UNIT *__fastcall ItemOnRemakeEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hPlayer;
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hGridItem;
	UNIT *hBeltItem;
	UNIT *hHandItem;
	DWORD hInventory;
	DWORD dwGrid;
	int nCategory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 2964
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
	D2ASSERT(hInventory);
	hItem = NULL;
	if (hUnit->eType != UNIT_PLAYER)
		return NULL;
	if (hUnit == hPlayer && tInfo.bMode == 0)
	{
		UNIT *hRemove;

		hGridItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
		D2ASSERT(hRemove == hGridItem);
		if (ITEMSTestCharmActive(hRemove, hUnit))
			ItemRemoveStatsFromUnit(hRemove, hUnit, FALSE, TRUE);
		dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, tInfo.bPage);
		INVENTORYRemoveItemAt(hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, tInfo.bPage);
		UIInvClearDescAndSelection();
		UnitDestroyById(hGridItem->dwId, hGridItem->eType);
		if (tInfo.bPage == 255)
		{
#line 2991
			ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
			return NULL;
		}
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
		ItemAddToInventoryGrid(tInfo.wX, tInfo.wY, tInfo.bPage, hUnit, hItem);
		if (ITEMSTestCharmActive(hItem, hUnit))
			ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
		UISendMouseMove();
	}
	else if (tInfo.bMode == 1)
	{
		UNIT *hRemove;
		UNIT *hBodyItem;

		hBodyItem = (UNIT *)INVENTORYGetLocSlot(hInventory, tInfo.bCategory);
		GfxPlayerRevive(hUnit);
		if (!hBodyItem)
			return NULL;
		INVENTORYOfferRemoveDelta(hInventory, hBodyItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
		INVENTORYGetEquipField(hUnit, hInventory, &hBodyItem, tInfo.bCategory);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBodyItem);
#line 3019
		D2ASSERT(hRemove == hBodyItem);
		ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
		INVENTORYClearLocSlot(hInventory, tInfo.bCategory);
		GfxUnitLoadSet(hUnit, 0);
		UnitDestroyById(hBodyItem->dwId, hBodyItem->eType);
		hBodyItem = NULL;
		if (hUnit == hPlayer)
		{
			UIInvClearDescAndSelection();
			if (tInfo.bCategory == 4)
				sgwRArmClass = 0;
			else if (tInfo.bCategory == 5)
				sgwLArmClass = 0;
		}
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
		ITEMSSetCategory(hItem, tInfo.bCategory);
		nCategory = 3;
		if (tInfo.bCategory == 11 || tInfo.bCategory == 12)
			nCategory = 4;
		if (!INVENTORYAddItem(hInventory, hItem, nCategory))
		{
			ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
			return NULL;
		}
		if (!ItemForceToBodyLoc(hInventory, hItem, tInfo.bCategory))
			return NULL;
		INVENTORYOfferAddDelta(hInventory, hItem);
		GfxUnitSetAllModesLoaded(hUnit, 0);
		if (ptCmd->bLook == 0 || ptCmd->bLook == 1)
			GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
		GfxUnitLoadSet(hUnit, 0);
		if (hUnit == hPlayer)
		{
			ItemSetWeaponClass(hItem, tInfo.bCategory);
			if (!ITEMSMaskFlags(tInfo.dwFlags, 8))
			{
				INVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
			}
		}
		ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
		ItemRecountWornItems(hUnit, TRUE);
		ItemValidateWornItems(hUnit, 1);
		UISendMouseMove();
	}
	else if (hUnit == hPlayer && tInfo.bMode == ITEM_MODE_INVBELT)
	{
		UNIT *hRemove;

		hBeltItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 3079
		D2ASSERT(hBeltItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBeltItem);
		D2ASSERT(hRemove == hBeltItem);
		INVENTORYClearBeltSlot(hInventory, D2CommonUnitGetX(hBeltItem));
		UIPanelResetBeltHover();
		UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hBeltItem), 0);
		if (ITEMSTestCharmActive(hBeltItem, hUnit))
			ItemRemoveStatsFromUnit(hBeltItem, hUnit, FALSE, TRUE);
		UnitDestroyById(hBeltItem->dwId, hBeltItem->eType);
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 3095
		D2ASSERT(tInfo.bMode == ITEM_MODE_INVBELT);
		D2CommonUnitSetX(hItem, tInfo.wX);
		D2CommonUnitSetY(hItem, tInfo.wY);
		if (INVENTORYAddItem(hInventory, hItem, 2))
		{
			if (!INVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem)))
			{
				MsgSendEndGameAndLeave();
				ClientSetExitOnReturn(FALSE);
				GameSetLeaveSent(TRUE);
				GameSetLeave();
#line 3105
				ErrorManagerLog("Unable to insert item in belt at %d in %s.  Quitting game", __LINE__, D2_THIS_FILE);
			}
			if (ITEMSTestCharmActive(hItem, hUnit))
				ItemAddStatsToUnit(hItem, hUnit, 0, FALSE);
			UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hItem), 1);
			UISendMouseMove();
			if (ITEMSMaskFlags(tInfo.dwFlags, 1024))
				GfxUnitAddOverlay(hItem, 70, 2, 0, 0, 0, 0, 0);
		}
		else
		{
#line 3125
			D2FATAL("[RECREATE ITEM BELT] Could not add to inventory!");
		}
	}
	else if (hUnit == hPlayer && tInfo.bMode == 4)
	{
		hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 3138
		D2ASSERT(hHandItem);
		UIPanelResetBeltHover();
		UnitDestroyById(hHandItem->dwId, hHandItem->eType);
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
		D2CommonUnitSetX(hItem, tInfo.wX);
		D2CommonUnitSetY(hItem, tInfo.wY);
		INVENTORYSetCursorItem(hInventory, hItem);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		UISendMouseMove();
	}
	if (hItem)
		ItemDestroyStatList(hItem);
	return hItem;
}

void __fastcall ItemOnStatListFree(SCMD_6F *ptCmd)
{
	ItemDestroyStatList(UnitGetFromId(ptCmd->dwId, ptCmd->bType));
}

void __fastcall ItemDestroyStatList(UNIT *hItem)
{
	DWORD hList;

#line 3173
	D2ASSERT(hItem);
	hList = StatsFindListByState(hItem, 54);
	if (hList)
	{
		D2CommonStatsUnitSetActiveStateBit(hItem, 54, 0);
		StatsUnitUnlinkList(hItem, hList);
		StatsListFree(hList);
		UnitUpdateAnimRate(hItem);
	}
}

void __fastcall ItemCreateStatList(UNIT *hItem)
{
	DWORD hList;

	hList = StatsFindListByState(hItem, 54);
	if (!hList)
	{
		hList = StatsAllocList(0, 2, 25, hItem->eType, hItem->dwId);
		StatsSetListState(hList, 54);
		StatsSetListRemoveCallback(hList, ItemOnStatListCallback);
		StatsUnitLinkList(hItem, hList);
		return;
	}
	StatsSetListState(hList, 54);
}

static void __fastcall ItemOnStatListCallback(DWORD dwUnit, DWORD dwState)
{
	D2CommonStatsUnitSetActiveStateBit(dwUnit, dwState, 0);
}

BOOL __fastcall ItemTestStatListOrPlayerState(UNIT *hUnit)
{
	UNIT *hPlayer;

	if (StatsFindListByMask(hUnit, 2))
		return TRUE;
	hPlayer = UnitGetPlayer();
	if (hPlayer && StatsGetState(hPlayer, 54))
		return TRUE;
	return FALSE;
}

void __fastcall ItemOnUsable(SCMD_70 *ptCmd)
{
	UNIT *hItem;
	UNIT *hUnit;
	DWORD hInventory;
	DWORD dwLook;
	DWORD dwMode;
	BYTE bLoc;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hItem)
		return;
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 3236
	D2ASSERT(hUnit);
	dwLook = UnitTestEquipSlotConflictRaw((DWORD)hUnit, (DWORD)hItem) & 255;
	dwMode = hItem->dwMode;
	if (ptCmd->dwAction == 256)
	{
		ITEMSDataSetFlags(hItem, 256, ptCmd->dwFlagValue);
		GfxPlayerRevive(hUnit);
		INVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
		if (dwMode == 1)
			ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, TRUE);
		GfxUnitSetTypeModesNotLoaded(hUnit, dwLook);
		GfxUnitLoadSet(hUnit, 0);
		ITEMSUpdateSet(hUnit, hItem, 1);
		ItemValidateWornItems(hUnit, 0);
	}
	else if (ptCmd->dwAction == 512)
	{
		ITEMSDataSetFlags(hItem, 256, 0);
		hInventory = hUnit->ptInventory;
		bLoc = D2CommonITEMSGetCategory(hItem);
		if (bLoc != 11 && bLoc != 12)
		{
			INVENTORYOfferRemoveDelta(hInventory, hItem);
			GfxUnitSetTypeModesNotLoaded(hUnit, dwLook);
			if (dwMode == 1 && !StatsTestModifying(hItem))
				ItemAddStatsToUnit(hItem, hUnit, 0, TRUE);
			INVENTORYOfferAddDelta(hInventory, hItem);
		}
		ITEMSUpdateSet(hUnit, hItem, 0);
		ItemValidateWornItems(hUnit, 1);
	}
}

void __fastcall ItemOnRemakeOnCursorEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hNewItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 3272
	D2ASSERT(hUnit);
	UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	hNewItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	D2ASSERT(hNewItem);
	StatsUnitSetValue(hNewItem, 70, 1);
	hInventory = hUnit->ptInventory;
	INVENTORYSetCursorItem(hInventory, hNewItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
}

void __fastcall ItemRemoveWornItems(UNIT *ptUnit)
{
	UNIT *hInvItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD hNode;
	DWORD hNext;

	if (!ptUnit)
		return;
	hInventory = ptUnit->ptInventory;
	if (!hInventory)
		return;
	for (hNode = (DWORD)INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
		hInvItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
#line 3301
		D2ASSERT(hInvItem);
		if (INVENTORYNodeGetCategory(hNode) != 3 && (INVENTORYNodeGetCategory(hNode) != 1 || !ITEMSTestCharmActive(hInvItem, ptUnit)))
			continue;
		GfxPlayerRevive(ptUnit);
		INVENTORYOfferRemoveDelta(hInventory, hInvItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hInvItem);
#line 3312
		D2ASSERT(hRemove);
		D2ASSERT(hRemove == hInvItem);
		if (INVENTORYNodeGetCategory(hNode) == 3)
			INVENTORYClearLocSlot(hInventory, INVENTORYFindSlotIndex(hInventory, hInvItem));
		ITEMSUpdateSet(ptUnit, hRemove, 1);
		ItemRemoveStatsFromUnit(hRemove, ptUnit, 0, 1);
		ItemRecountWornItems(ptUnit, TRUE);
	}
	INVENTORYSoftReset(hInventory);
}

DWORD __fastcall ItemGetSoundByIndex(BYTE bSound)
{
	if (!((WORD)bSound >= sgtItemData.sgawNumItemSounds[0])) {
		return sgtItemData.sgatItemSound[bSound].dwSound; }
	return 0;
}
