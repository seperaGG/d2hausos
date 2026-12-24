#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\UNIT\\Item.cpp"
#define D2RE_NO_PROGRAM_NEW
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

static WORD sgwRArmClass;
static WORD sgwLArmClass;

static void __fastcall ItemSetLightColor(UNIT *ptUnit);
static void __fastcall ItemOnGridCursorForPutInGrid(SCMD_ITEM *ptCmd);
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

#define ITEM_VERSION		87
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
static UNIT *__fastcall ItemCreateFromMessage(DWORD dwItemId, WORD wClass, WORD wX, WORD wY, DWORD dwMode, SCMD_ITEM *ptCmd, BOOL fOwn);
static UNIT *__fastcall ItemCreateFromMessageEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo, WORD wX, WORD wY, BOOL fOwn);
static void __fastcall ItemRollQualityMods(UNIT *hItem, SCMD_ITEM *ptCmd);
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
	DWORD sgadwQualities[6];
	DWORD sgnQualities[1];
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
		7,
		6,
		5,
		4,
		3,
		2,
	},
	{
		6,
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
#line 235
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
	UNIT *hWeapon;
	DWORD eUnitType;

	if (hUnit)
	{
		eUnitType = hUnit->eType;
		if (eUnitType == UNIT_PLAYER)
		{
			hInventory = hUnit->ptInventory;
			hWeapon = (UNIT *)INVENTORYFindEquippedMatch(hInventory);
		}
#line 369
		if (!ITEMSDataTestFlagsDebug(hItem, 256) || dwArg3)
			StatsUnitRemoveDye(hUnit, hItem);
		if (dwClampToMax)
			StatsUnitClampToMax(hUnit);
		ItemSetListStatLights(hUnit, (DWORD)hItem, 0);
		SkillsUpdateItemSkills(hUnit, hItem, TRUE);
	}
}

void __fastcall ItemChangeMode(UNIT *ptUnit, DWORD hRoom, int nX, int nY, int nMode, BOOL fNewItem)
{
	ITEMSTXT *ptItemStats;
	DWORD dwArg;
	DWORD dwInst;

#line 1125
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
#line 1161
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
#line 1209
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
#line 1235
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

void __fastcall ItemOnSpawn(SCMD_ITEM *ptCmd)
{
	UNIT *hNewItem;

#line 1261
	D2ASSERT(ptCmd);
	hNewItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, ptCmd->bMode, ptCmd, FALSE);
#line 1264
	D2ASSERT(hNewItem);
	ItemDestroyStatList(hNewItem);
}

static inline void ItemRollEthereal(UNIT *hItem)
{
	SeedRand(ITEMSGetItemSeed(hItem), 100);
#line 432
	if (ITEMSDataTestFlagsDebug(hItem, 4194304))
		ITEMSModsCalcEtherealMods(hItem);
}

static inline void ItemInitArmorClass(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD nACValue, nMaxAC;
	int nMinAC;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 448
	D2ASSERT(ptItemStats);
	nMinAC = ptItemStats->minac;
	nMaxAC = ptItemStats->maxac;
	nACValue = ITEM_RANDOM(&hItem->tSeed, nMaxAC - nMinAC) + nMinAC;
#line 453
	D2ASSERT(nACValue <= nMaxAC);
	StatsUnitSetValue(hItem, 31, nACValue);
}

static inline void ItemInitWeaponDamage(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD hList;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 466
	D2ASSERT(ptItemStats);
	if (ptItemStats->maxdam)
		StatsUnitSetValue(hItem, 22, ptItemStats->maxdam);
	if (ptItemStats->mindam)
		StatsUnitSetValue(hItem, 21, ptItemStats->mindam);
	if (ptItemStats->bTwoHandMinDam)
		StatsUnitSetValue(hItem, 23, ptItemStats->bTwoHandMinDam);
	if (ptItemStats->bTwoHandMaxDam)
		StatsUnitSetValue(hItem, 24, ptItemStats->bTwoHandMaxDam);
	if (ptItemStats->maxmisdam)
	{
		hList = StatsFindListByMask(hItem, 64);
		StatsListSetValueA(hList, 159, ptItemStats->minmisdam);
		StatsListSetValueA(hList, 160, ptItemStats->maxmisdam);
	}
}

static void __fastcall ItemChangeModeAndPage(UNIT *ptItem, WORD wX, WORD wY, int nMode, BOOL fRoom, BYTE bPage)
{
	DWORD hRoom;

#line 858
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

static inline void ItemInitStats(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	ITEMSTXT *ptItemStats;

	if (D2CommonITEMSGetType(hItem) == 4)
	{
		SeedRand(&hItem->tSeed, 100);
		StatsUnitSetValue(hItem, 14, ptCmd->dwQuantity);
	}
	else if (ITEMSGetQuiver(hItem))
	{
		SeedRand(&hItem->tSeed, 100);
		StatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
	}
	else
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		if (D2CommonITEMSIsA(hItem, 50))
		{
			StatsUnitSetValue(hItem, 20, ptItemStats->block);
			StatsUnitSetValue(hItem, 67, -ptItemStats->speed);
			SeedRand(&hItem->tSeed, 100);
			StatsUnitSetValue(hItem, 72, ptCmd->wDurability);
			StatsUnitSetValue(hItem, 73, ptCmd->wMaxDurability);
			ItemInitArmorClass(hItem);
		}
		else if (D2CommonITEMSIsA(hItem, 45))
		{
			if (ITEMSGetTypeStackable(hItem))
			{
				SeedRand(&hItem->tSeed, 100);
				StatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
			}
			SeedRand(&hItem->tSeed, 100);
			StatsUnitSetValue(hItem, 72, ptCmd->wDurability);
			StatsUnitSetValue(hItem, 73, ptCmd->wMaxDurability);
			ItemInitWeaponDamage(hItem);
			StatsUnitSetValue(hItem, 68, -ptItemStats->speed);
		}
		else
		{
			if (ITEMSGetTypeStackable(hItem))
			{
				SeedRand(&hItem->tSeed, 100);
				StatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
			}
			else
				StatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
			if (D2CommonITEMSGetType(hItem) == 11)
				ITEMSRollElixirKind(hItem);
		}
	}
	ITEMSDataSetPage(hItem, ptCmd->bPage);
	ITEMSDataSetModType(hItem, ptCmd->bModType);
	if (ITEMSGetVarInvGfx(hItem))
	{
		int nVarInvGfx = ITEMSGetVarInvGfx(hItem);
		ITEMSDataSetGfxIndex(hItem, ITEM_RANDOM(&hItem->tSeed, nVarInvGfx));
	}
	ItemRollQualityMods(hItem, ptCmd);
}

static UNIT *__fastcall ItemCreateFromMessage(DWORD dwItemId, WORD wClass, WORD wX, WORD wY, DWORD dwMode, SCMD_ITEM *ptCmd, BOOL fOwn)
{
	UNIT *hItem;

	hItem = UnitCreateById(dwItemId, wClass, wX, wY, UNIT_ITEM, dwMode);
	if (!hItem)
	{
		hItem = ItemOnRemake(ptCmd);
#line 881
		D2ASSERTMSG(hItem, "Item already exists on the client AND it could not be recreated!");
		return hItem;
	}
	ITEMSDataSetVersion(hItem, ptCmd->wVersion);
	hItem->dwInitSeed = ptCmd->dwInitSeed;
	SeedSet(&hItem->tSeed, hItem->dwInitSeed);
	ITEMSDataSetFlags(hItem, 4096, ITEMSMaskFlags(ptCmd->dwFlags, 4096));
	ITEMSDataSetFlags(hItem, 256, ITEMSMaskFlags(ptCmd->dwFlags, 256));
	ITEMSDataSetFlags(hItem, 16384, ITEMSMaskFlags(ptCmd->dwFlags, 16384));
	ITEMSDataSetFlags(hItem, 131072, ITEMSMaskFlags(ptCmd->dwFlags, 131072));
	if (!ITEMSMaskFlags(ptCmd->dwFlags, 16))
		ITEMSDataSetFlags(hItem, 16, 0);
	else
	{
		ITEMSDataSetFlags(hItem, 16, 1);
		ITEMSSetItemSeedValue(hItem, ptCmd->dwSeedValue);
		SeedSet(ITEMSGetItemSeed(hItem), ITEMSGetItemSeedValue(hItem));
		ITEMSDataSetFlags(hItem, 2048, ITEMSMaskFlags(ptCmd->dwFlags, 2048));
		ITEMSDataSetFlags(hItem, 4194304, ITEMSMaskFlags(ptCmd->dwFlags, 4194304));
		ITEMSDataSetFlags(hItem, 16777216, ITEMSMaskFlags(ptCmd->dwFlags, 16777216));
#line 913
		D2ASSERT(ptCmd->wLevelId != 0);
		ITEMSSetLevelId(hItem, ptCmd->wLevelId);
	}
	if (D2CommonITEMSGetType(hItem) == 7)
	{
		ITEMSDataSetUniqueOrSetRow(hItem, ptCmd->wUniqueOrSetRow);
		ITEMSSetNameBuffer(hItem, ptCmd->field_32);
		ITEMSDataSetEarLevel(hItem, ptCmd->field_07);
		ITEMSDataSetFlags(hItem, 32768, ITEMSMaskFlags(ptCmd->dwFlags, 32768));
	}
	if (ITEMSMaskFlags(ptCmd->dwFlags, 16777216))
		ITEMSSetNameBuffer(hItem, ptCmd->field_32);
	if (ITEMSMaskFlags(ptCmd->dwFlags, 2))
	{
		ITEMSDataSetFlags(hItem, 2, 0);
#line 935
		if (fOwn && !ITEMSDataTestFlagsDebug(hItem, 16))
			MsgSendCommandDword(55, dwItemId);
	}
	ITEMSDataSetMagicPrefix(hItem, ptCmd->wMagicPrefix);
	ITEMSDataSetMagicSuffix(hItem, ptCmd->wMagicSuffix);
	ItemInitStats(hItem, ptCmd);
	return hItem;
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
#line 974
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
#line 1006
		if (fOwn && !ITEMSDataTestFlagsDebug(hItem, 16))
			MsgSendCommandDword(55, ptCmd->dwId);
	}
	return hItem;
}

static inline void ItemRollQuality(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	ITEMRATIOTXT *ptRatio;
	DWORD hSeed;
	int nChance;
	DWORD i;

	ptRatio = (ITEMRATIOTXT *)ItemTblsGetItemRatio(hItem->dwClassId, GameGetDifficulty(), ITEMSDataGetVersion(hItem));
#line 629
	D2ASSERT(ptRatio);
	nChance = 0;
	for (i = 0; i < sgtItemData.sgnQualities[0]; i++)
	{
		switch (sgtItemData.sgadwQualities[i])
		{
		case 7:
			nChance = ptRatio->Unique - ptCmd->wLevelId;
			break;
		case 6:
			nChance = ptRatio->Rare - ptCmd->wLevelId;
			break;
		case 5:
			nChance = ptRatio->Set - ptCmd->wLevelId;
			break;
		case 4:
			nChance = ptRatio->Magic - ptCmd->wLevelId / ptRatio->MagicDivisor;
			break;
		case 3:
			nChance = ptRatio->HiQuality - ptCmd->wLevelId / ptRatio->HiQualityDivisor;
			break;
		case 2:
			nChance = ptRatio->Normal - ptCmd->wLevelId / ptRatio->NormalDivisor;
			break;
		}
		if (nChance <= 0)
			nChance = 1;
		hSeed = (DWORD)ITEMSGetItemSeed(hItem);
		if (!ITEM_RANDOM(hSeed, nChance))
			break;
	}
}

static inline void ItemMakeUnique(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	DWORD dwUnique;

	ITEMSDataSetUniqueOrSetRow(hItem, -1);
	ITEMSDataSetUniqueOrSetRow(hItem, ptCmd->wUniqueOrSetRow);
	dwUnique = ItemTblsGetUniqueItem(D2CommonITEMSDataGetUniqueOrSetRow(hItem));
	if (dwUnique)
		ITEMSModsApply(3, 0, hItem, dwUnique, 0, 0);
	else
#line 528
		D2FATAL("This is bad! Very bad! Server determines modtype!");
}

static void __fastcall ItemClearMagicAffixes(UNIT *hItem, DWORD i)
{
	ITEMSDataSetMagicPrefixAt(hItem, -1, i);
	ITEMSDataSetMagicSuffixAt(hItem, -1, i);
}

static __inline void __fastcall ItemSetBookSpell(UNIT *hItem, BOOL fScroll)
{
	ITEMSDataSetMagicSuffixAt(hItem, ITEMSFindBook(hItem, fScroll), 0);
}

static __inline void __fastcall ItemClearRareAffixes(UNIT *hItem)
{
	ITEMSDataSetRarePrefix(hItem, -1);
	ITEMSDataSetRareSuffix(hItem, -1);
}

static __inline void __fastcall ItemClearUniqueOrSetRow(UNIT *hItem)
{
	ITEMSDataSetUniqueOrSetRow(hItem, -1);
}

static void __fastcall ItemRollMagicMods(UNIT *hItem, int nLevel)
{
	BOOL fNeedSuffix;

	fNeedSuffix = FALSE;
	if (ITEMSDataGetMagicPrefix(hItem) != (DWORD)-1)
		ITEMSDataSetMagicPrefixAt(hItem, ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, TRUE), 0);
	else if (ITEMSDataGetMagicSuffix(hItem) == (DWORD)-1)
	{
		ITEMSDataSetMagicPrefixAt(hItem, ITEMSChooseNormalMagicAffix(hItem, TRUE, FALSE, TRUE, TRUE), 0);
		if (ITEMSDataGetMagicPrefixAt(hItem, 0) == (DWORD)-1)
			fNeedSuffix = TRUE;
	}
	if (ITEMSDataGetMagicSuffix(hItem) != (DWORD)-1)
		ITEMSDataSetMagicSuffixAt(hItem, ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, FALSE), 0);
	else if (ITEMSDataGetMagicPrefix(hItem) == (DWORD)-1)
		ITEMSDataSetMagicSuffixAt(hItem, ITEMSChooseNormalMagicAffix(hItem, TRUE, fNeedSuffix, TRUE, FALSE), 0);
	if (ITEMSDataGetMagicSuffixAt(hItem, 0) == (DWORD)-1 && ITEMSDataGetMagicPrefixAt(hItem, 0) == (DWORD)-1)
#line 510
		D2FATAL("This is bad! Very bad! Could not create magic item on client!");
	ITEMSAddRandomSkillStatsByType(hItem, nLevel);
}

static inline void __fastcall ItemStepSocketSeed(UNIT *hItem)
{
	if (ITEMSGetTypeHasInv(hItem) && !ITEMSGetTypeStackable(hItem) && ITEMSGetTypeGemSockets(hItem))
	{
		void *ptSeed = ITEMSGetItemSeed(hItem);
		SeedRand(ptSeed, 100);
	}
}

static void __fastcall ItemRollCharmMods(UNIT *hItem, int nLevel)
{
	int nPrefix, nSuffix;

	if (ITEMSDataGetMagicPrefix(hItem) != (DWORD)-1)
	{
		nPrefix = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, TRUE);
#line 539
		D2ASSERT(nPrefix != -1);
		ITEMSDataSetMagicPrefixAt(hItem, nPrefix, 0);
	}
	else if (ITEMSDataGetMagicSuffix(hItem) != (DWORD)-1)
	{
		nSuffix = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, FALSE);
#line 544
		D2ASSERT(nSuffix != -1);
		ITEMSDataSetMagicSuffixAt(hItem, nSuffix, 0);
	}
	else if (!SeedRand(ITEMSGetItemSeed(hItem), 2))
	{
		nPrefix = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, TRUE);
		if (nPrefix == -1)
		{
			nSuffix = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, FALSE);
#line 553
			D2ASSERT(nSuffix != -1);
			ITEMSDataSetMagicSuffixAt(hItem, nSuffix, 0);
		}
		else
			ITEMSDataSetMagicPrefixAt(hItem, nPrefix, 0);
	}
	else
	{
		nSuffix = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, FALSE);
		if (nSuffix == -1)
		{
			nPrefix = ITEMSChooseNormalMagicAffix(hItem, TRUE, TRUE, TRUE, TRUE);
#line 562
			D2ASSERT(nPrefix != -1);
			ITEMSDataSetMagicPrefixAt(hItem, nPrefix, 0);
		}
		else
			ITEMSDataSetMagicSuffixAt(hItem, nSuffix, 0);
	}
}

static inline void __fastcall ItemMakeNormal(UNIT *hItem, int nLevel)
{
	switch (D2CommonITEMSGetType(hItem))
	{
	case 13:
		ItemRollCharmMods(hItem, nLevel);
		break;
	case 18:
		ItemSetBookSpell(hItem, FALSE);
		break;
	case 22:
		ItemSetBookSpell(hItem, TRUE);
		break;
	default:
		ITEMSAddRandomSkillStatsByType(hItem, nLevel);
		if (ITEMSDataGetVersion(hItem) < 1)
			ItemStepSocketSeed(hItem);
	}
}

static void __fastcall ItemRollQualityMods(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	DWORD eModType;
	DWORD i;

	for (i = 0; i < 3; i++)
		ItemClearMagicAffixes(hItem, i);
	ItemClearRareAffixes(hItem);
#line 685
	D2ASSERT(ITEMSDataGetModType(hItem) != ITEMMODTYPE_ANY);
	ItemRollQuality(hItem, ptCmd);
	eModType = ITEMSDataGetModType(hItem);
#line 692
	if (!ITEMSDataTestFlagsDebug(hItem, 16))
		return;
	switch (eModType)
	{
	case 1:
		ITEMSMakeLowQuality(hItem);
		break;
	case 2:
		if (D2CommonITEMSGetType(hItem) == 40)
			ITEMSDataSetUniqueOrSetRow(hItem, ptCmd->wUniqueOrSetRow);
		ItemMakeNormal(hItem, ptCmd->wLevelId);
		break;
	case 3:
		ItemClearUniqueOrSetRow(hItem);
		ITEMSMakeHiQuality(hItem, ptCmd->wLevelId);
		break;
	case 6:
		ItemClearRareAffixes(hItem);
		ITEMSMakeRare(hItem, ptCmd->wLevelId);
		break;
	case 4:
		ItemRollMagicMods(hItem, ptCmd->wLevelId);
		break;
	case 7:
		ItemMakeUnique(hItem, ptCmd);
		break;
	case 5:
		ItemClearUniqueOrSetRow(hItem);
		ITEMSMakeSet(hItem, 0);
		break;
	default:
#line 736
		D2ASSERT(0);
	}
	if (ITEMSDataGetVersion(hItem) >= 1)
	{
		if ((D2CommonITEMSIsA(hItem, 45) || D2CommonITEMSIsA(hItem, 50)) && ITEMSTestTypeHasDurability(hItem) && (int)ITEMSDataGetModType(hItem) >= 2)
			ItemRollEthereal(hItem);
		if (eModType > 0 && eModType <= 3)
			ItemStepSocketSeed(hItem);
	}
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
#line 1284
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
#line 1288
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

void __fastcall ItemOnSpawnOnCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hGroundItem;
	DWORD hInventory;

#line 1301
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hInventory = hOwner->ptInventory;
	if (hOwner != UnitGetPlayer() || ptCmd->bMode != 4)
		return;
#line 1307
	D2ASSERT(!UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM));
	hGroundItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 4, ptCmd, FALSE);
#line 1310
	D2ASSERT(hGroundItem);
	INVENTORYSetCursorItem(hInventory, hGroundItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hGroundItem);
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
#line 1337
	D2ASSERT(!UnitGetFromId(ptCmd->dwId, UNIT_ITEM));
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 1339
	D2ASSERT(hItem);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnDrop(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hCursorItem;
	DWORD hInventory;
	DWORD hRoom;
	WORD wX, wY;
	BYTE bArg;

#line 1352
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
	{
		hInventory = hOwner->ptInventory;
		hCursorItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
		if (hCursorItem && hCursorItem == hItem)
		{
			INVENTORYSetCursorItem(hInventory, 0);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		}
		if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 5, ptCmd, FALSE);
#line 1372
			D2ASSERT(hItem);
		}
		else
		{
			bArg = ptCmd->bPage;
			wY = ptCmd->wY;
			wX = ptCmd->wX;
			hRoom = 0;
			if (wX || wY)
				hRoom = UnitFindRoom(wX, wY);
			ItemChangeMode(hItem, hRoom, wX, wY, 5, FALSE);
			ITEMSDataSetPage(hItem, bArg);
		}
	}
	else
		hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 5, ptCmd, FALSE);
	if (hItem)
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
#line 1428
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
	ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, 5, TRUE, tInfo.bPage);
}

void __fastcall ItemOnGround(SCMD_ITEM *ptCmd)
{
	UNIT *hItem;
	UNIT *hPlayer;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwLoc;

#line 1440
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
	{
		switch (hItem->dwMode)
		{
		case 0:
#line 1469
			D2FATAL("[UnitItemPlaceItemGround] This should never happen!\n");
			break;
		case 1:
			hPlayer = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 1447
			D2ASSERT(hPlayer);
#line 1448
			D2ASSERT(UnitGetType(hPlayer) == UNIT_PLAYER);
			hInventory = hPlayer->ptInventory;
			GfxPlayerRevive(hPlayer);
			INVENTORYOfferRemoveDelta(hInventory, hItem);
			GfxUnitSetTypeModesNotLoaded(hPlayer, UnitTestEquipSlotConflict(hPlayer, hItem));
			dwLoc = D2CommonITEMSGetCategory(hItem);
			INVENTORYGetEquipField(hPlayer, hInventory, &hItem, dwLoc);
			hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
			if (hRemove)
			{
#line 1458
				D2ASSERT(hRemove == hItem);
				INVENTORYClearLocSlot(hInventory, dwLoc);
				ItemRemoveStatsFromUnit(hRemove, hPlayer, FALSE, TRUE);
			}
			ItemRecountWornItems(hPlayer, TRUE);
			GfxUnitLoadSet(hPlayer, 0);
		}
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	}
	hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 3, ptCmd, FALSE);
	if (hItem)
		ItemDestroyStatList(hItem);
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
#line 1058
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
#line 1076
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

#line 257
	D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 259
	D2ASSERT(ptItemStats);
	ptGemMods = ItemTblsGetGem(ptItemStats->gemoffset);
#line 261
	D2ASSERT(ptGemMods);
	ITEMSModsApply(2, 0, hItem, ptGemMods, D2CommonITEMSGemApplyType(hUnit), 0);
}

static inline void ItemApplyRuneMods(UNIT *hItem, UNIT *hUnit)
{
	ITEMSTXT *ptItemStats;
	DWORD ptGemMods;

#line 269
	D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 271
	D2ASSERT(ptItemStats);
	ptGemMods = ItemTblsGetGem(ptItemStats->gemoffset);
#line 273
	D2ASSERT(ptGemMods);
	ITEMSModsApply(5, hUnit, hItem, ptGemMods, D2CommonITEMSGemApplyType(hUnit), 0);
	D2CommonITEMSCalculateRuneItemMods(hUnit, hItem, 0);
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
#line 284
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
#line 312
		if (!ITEMSDataTestFlagsDebug(hItem, 256) || fForce)
			StatsUnitApplyDye(hUnit, hItem, fJoin);
	}
#line 324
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
#line 1526
			D2FATAL("[UnitItemPlaceItemGroundEx] This should never happen!\n");
			break;
		case 1:
			hPlayer = UnitGetPlayer();
#line 1505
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
#line 1515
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
#line 1534
	D2ASSERT(hItem);
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnToGrid(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hHandItem;
	BOOL fOwn;
	BYTE bArg;

#line 1595
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hHandItem)
	{
		if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 1605
			D2ASSERT(hHandItem);
		}
		else
		{
			bArg = ptCmd->bPage;
			ItemChangeModeAndPage(hHandItem, ptCmd->wX, ptCmd->wY, ptCmd->bMode, FALSE, bArg);
		}
	}
	else
	{
		fOwn = FALSE;
		if (hOwner == UnitGetPlayer())
			fOwn = TRUE;
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, fOwn);
	}
	if (ptCmd->bPage == 255)
	{
#line 1621
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	ItemAddToInventoryGrid(ptCmd->wX, ptCmd->wY, ptCmd->bPage, hOwner, hHandItem);
	if (ITEMSTestCharmActive(hHandItem, hOwner))
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
	UISendMouseMove();
	if (hHandItem)
	{
		ItemDestroyStatList(hHandItem);
		UINPCMenuOnGridItemPut(ptCmd->dwItemId);
	}
}

static void __fastcall ItemAddToInventoryGrid(WORD wX, WORD wY, BYTE bPage, UNIT *hOwner, UNIT *hItem)
{
	DWORD hInventory;
	DWORD dwGrid, dwY, dwX;
	ITEMSTXT *ptRow;

	D2CommonUnitSetX(hItem, wX);
	D2CommonUnitSetY(hItem, wY);
	hInventory = hOwner->ptInventory;
#line 1548
	D2ASSERT(hInventory);
	if (!INVENTORYAddItem(hInventory, hItem, 1))
		return;

	if (!INVENTORYPlaceItemAt(hInventory, hItem, D2CommonUnitGetX(hItem), D2CommonUnitGetY(hItem), D2CommonUnitGetInvRecordIndex(hOwner, bPage), 1, bPage))
	{
#line 1551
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
#line 1666
			D2ASSERT(hItem);
		}
		else
			ItemChangeModeAndPage(hItem, tInfo.wX, tInfo.wY, tInfo.bMode, FALSE, tInfo.bPage);
	}
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, TRUE);
	if (tInfo.bPage == 255)
	{
#line 1680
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

void __fastcall ItemOnGridToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hGridItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	BYTE bPage, bArg;

#line 1707
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hGridItem)
	{
		if (ptCmd->bPage == 1)
			UnitGetPlayer();
#line 1732
		ErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	hInventory = hOwner->ptInventory;
#line 1736
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
	if (!hRemove)
	{
		if (ptCmd->bPage == 2 && hOwner == UnitGetPlayer())
			return;
#line 1750
		ErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s for item %s\n", __LINE__, D2_THIS_FILE, ((ITEMSTXT *)ItemTblsGetItemStats(hGridItem->dwClassId))->name);
		return;
	}
#line 1753
	D2ASSERT(hRemove == hGridItem);
	bPage = D2CommonITEMSDataGetPage(hGridItem);
	dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, bPage);
	INVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (ITEMSTestCharmActive(hGridItem, hOwner))
		ItemRemoveStatsFromUnit(hGridItem, hOwner, FALSE, TRUE);
	if (!ITEMSMaskFlags(ptCmd->dwFlags, 32))
	{
		if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 1770
			D2ASSERT(hGridItem);
		}
		else
		{
			bArg = ptCmd->bPage;
			ItemChangeModeAndPage(hGridItem, ptCmd->wX, ptCmd->wY, ptCmd->bMode, FALSE, bArg);
		}
		ITEMSDataSetPage(hGridItem, 255);
		INVENTORYSetCursorItem(hInventory, hGridItem);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		ItemDestroyStatList(hGridItem);
	}
	else
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		if (hOwner == UnitGetPlayer())
		{
			if (ptCmd->bPage == 1)
				SoundInstCreateOrReuse(1, NULL, 0, 0, 0);
			else
				CursorSetHeldItem(NULL);
		}
	}
	if (hOwner == UnitGetPlayer())
		UINPCMenuOnGridItemLeft(ptCmd->dwItemId);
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
#line 1836
		ErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	hInventory = hOwner->ptInventory;
#line 1841
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
	if (!hRemove)
	{
		if (tInfo.bPage == 2 && hOwner == UnitGetPlayer())
			return;
#line 1855
		ErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s for item %s\n", __LINE__, D2_THIS_FILE, ((ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId))->name);
		return;
	}
#line 1858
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
#line 1877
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
#line 2047
		if (hItem && !ITEMSDataTestFlagsDebug(hItem, 256)
#line 2049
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
#line 2072
			if (hItem && !ITEMSDataTestFlagsDebug(hItem, 256)
#line 2074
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
#line 2121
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
#line 2139
		if (dwCategory == 4 || ITEMSDataTestFlagsDebug(hItem, 256))
			continue;
		if (D2CommonITEMSTestFitsInventorySpace2(hItem, hUnit, dwArg, 0, 0, 0) && ItemTestQuiverWeapon(hInventory, hItem))
		{
#line 2157
			if (ITEMSDataTestFlagsDebug(hItem, 16384))
			{
				ItemEnableWorn(hUnit, hItem);
			}
		}
#line 2166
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

void __fastcall ItemOnToBodyLoc(SCMD_ITEM *ptCmd)
{
	int nCategory;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hHandItem;
	DWORD hInventory;
	BOOL fOwn;
	BYTE bPage;

#line 2316
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hHandItem)
	{
		if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2328
			D2ASSERT(hHandItem);
		}
		else
		{
			bPage = ptCmd->bPage;
			ItemChangeModeAndPage(hHandItem, 0, 0, ptCmd->bMode, FALSE, bPage);
		}
	}
	else
	{
		fOwn = FALSE;
		if (hOwner == hPlayer)
			fOwn = TRUE;
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, fOwn);
	}
	ITEMSSetCategory(hHandItem, ptCmd->bBodyLoc);
	hInventory = hOwner->ptInventory;
#line 2346
	D2ASSERT(hInventory);
	nCategory = 3;
	if (ptCmd->bBodyLoc == 11 || ptCmd->bBodyLoc == 12)
		nCategory = 4;
	if (!INVENTORYAddItem(hInventory, hHandItem, nCategory))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hHandItem, ptCmd->bBodyLoc))
		return;
	GfxPlayerRevive(hOwner);
	INVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
		GfxUnitLoadSet(hOwner, 0);
		if (hOwner == hPlayer)
		{
			ItemSetWeaponClass(hHandItem, ptCmd->bBodyLoc);
			if (!ITEMSMaskFlags(ptCmd->dwFlags, 8))
			{
				INVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
			}
		}
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner, TRUE);
		ItemValidateWornItems(hOwner, 0);
		UISendMouseMove();
	}
	else
	{
#line 2389
		D2ASSERT(0);
	}
	if (hHandItem)
	{
		ItemDestroyStatList(hHandItem);
		UINPCMenuOnBodyItemPut(ptCmd->dwItemId);
	}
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
#line 2422
			D2ASSERT(hHandItem);
		}
		else
			ItemChangeModeAndPage(hHandItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	}
	else
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, hOwner == hPlayer);
	ITEMSSetCategory(hHandItem, tInfo.bCategory);
	hInventory = hOwner->ptInventory;
#line 2437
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
#line 2484
		D2ASSERT(0);
	}
	ItemDestroyStatList(hHandItem);
	UINPCMenuOnBodyItemPut(hHandItem->dwId);
}

void __fastcall ItemOnSwapHands(SCMD_ITEM *ptCmd)
{
	int nCategory;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hOpposite;
	UNIT *hRemove;
	UNIT *hHandItem;
	DWORD hInventory;
	BYTE bOpposite;
	BYTE bPage;

#line 2498
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	bOpposite = ptCmd->bBodyLoc == 5 ? 4 : 5;
	hInventory = hOwner->ptInventory;
	hOpposite = (UNIT *)INVENTORYGetLocSlot(hInventory, bOpposite);
#line 2512
	D2ASSERT(hOpposite);
	GfxPlayerRevive(hOwner);
	INVENTORYOfferRemoveDelta(hInventory, hOpposite);
	GfxUnitSetTypeModesNotLoaded(hOwner, UnitTestEquipSlotConflict(hOwner, hOpposite));
	INVENTORYGetEquipField(hOwner, hInventory, &hOpposite, bOpposite);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hOpposite);
#line 2519
	D2ASSERT(hRemove);
#line 2520
	D2ASSERT(hRemove == hOpposite);
	ITEMSUpdateSet(hOwner, hRemove, 1);
	ItemRemoveStatsFromUnit(hRemove, hOwner, 0, 1);
	INVENTORYClearLocSlot(hInventory, bOpposite);
	GfxUnitLoadSet(hOwner, 0);
	if (hOwner == hPlayer)
	{
		UIInvClearDescAndSelection();
		if (ptCmd->bBodyLoc == 4)
			sgwRArmClass = 0;
		else if (ptCmd->bBodyLoc == 5)
			sgwLArmClass = 0;
		bPage = ptCmd->bPage;
		ItemChangeModeAndPage(hOpposite, 0, 0, 4, FALSE, bPage);
		ITEMSSetCategory(hOpposite, 0);
		INVENTORYSetCursorItem(hInventory, hOpposite);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	}
	if (hOpposite)
		ItemDestroyStatList(hOpposite);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hHandItem)
	{
		if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2556
			D2ASSERT(hHandItem);
		}
		else
		{
			BYTE bArg;

			bArg = ptCmd->bPage;
			ItemChangeModeAndPage(hHandItem, 0, 0, ptCmd->bMode, FALSE, bArg);
		}
	}
	else
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
	ITEMSSetCategory(hHandItem, ptCmd->bBodyLoc);
	nCategory = 3;
	if (ptCmd->bBodyLoc == 11 || ptCmd->bBodyLoc == 12)
		nCategory = 4;
	if (!INVENTORYAddItem(hInventory, hHandItem, nCategory))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hHandItem, ptCmd->bBodyLoc))
		return;
	GfxPlayerRevive(hOwner);
	INVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
		GfxUnitLoadSet(hOwner, 0);
		ItemSetWeaponClass(hHandItem, ptCmd->bBodyLoc);
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner, TRUE);
		ItemValidateWornItems(hOwner, 1);
		UISendMouseMove();
	}
	else
	{
#line 2600
		D2ASSERT(0);
	}
	if (hHandItem)
		ItemDestroyStatList(hHandItem);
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
#line 2629
	D2ASSERT(hOpposite);
	GfxPlayerRevive(hOwner);
	INVENTORYOfferRemoveDelta(hInventory, hOpposite);
	GfxUnitSetTypeModesNotLoaded(hOwner, UnitTestEquipSlotConflict(hOwner, hOpposite));
	INVENTORYGetEquipField(hOwner, hInventory, &hOpposite, nOpposite);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hOpposite);
#line 2636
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
#line 2672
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
#line 2711
		D2ASSERT(0);
	}
	ItemDestroyStatList(hHandItem);
}

static inline void ItemTakeOffBodyLoc(UNIT *hUnit, DWORD hInventory, UNIT **phItem, SCMD_ITEM *ptCmd)
{
	GfxPlayerRevive(hUnit);
	INVENTORYOfferRemoveDelta(hInventory, *phItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->field_01);
	INVENTORYGetEquipField(hUnit, hInventory, phItem, ptCmd->bBodyLoc);
}

void __fastcall ItemOnBodyLocToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hPlayer;
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	UNIT *hVerify;
	DWORD hInventory;
	int nMode;
	BYTE bPage;
	BOOL fCursor;

#line 2724
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2728
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 2730
	D2ASSERT(hInventory);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
	if (!hItem)
		return;
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 2745
	D2ASSERT(hRemove);
#line 2746
	D2ASSERT(hRemove == hItem);
	INVENTORYClearLocSlot(hInventory, ptCmd->bBodyLoc);
	ITEMSUpdateSet(hUnit, hRemove, 1);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	ItemRecountWornItems(hUnit, TRUE);
	GfxUnitLoadSet(hUnit, 0);
	fCursor = FALSE;
	if (hUnit == hPlayer)
	{
		UINPCMenuOnBodyItemLeft(ptCmd->dwItemId);
		UIInvClearDescAndSelection();
		if (ptCmd->bBodyLoc == 4)
			sgwRArmClass = 0;
		else if (ptCmd->bBodyLoc == 5)
			sgwLArmClass = 0;
		if (!ITEMSMaskFlags(ptCmd->dwFlags, 32))
		{
			if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
			{
				UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
				hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2771
				D2ASSERT(hItem);
			}
			else
			{
				bPage = ptCmd->bPage;
				nMode = ptCmd->bMode;
				ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
			}
			ITEMSSetCategory(hItem, 0);
			INVENTORYSetCursorItem(hInventory, hItem);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
			ItemValidateWornItems(hUnit, 1);
			fCursor = TRUE;
		}
	}
	else
	{
		hVerify = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2787
		D2ASSERT(hVerify == hRemove);
	}
	if (!fCursor)
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	else if (hItem)
		ItemDestroyStatList(hItem);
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
#line 2815
	D2ASSERT(hInventory);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, tInfo.bCategory);
	if (!hItem)
		return;
	GfxPlayerRevive(hUnit);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	INVENTORYGetEquipField(hUnit, hInventory, &hItem, tInfo.bCategory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 2826
	D2ASSERT(hRemove);
#line 2827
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
#line 2852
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
#line 2871
		D2ASSERT(hVerify == hRemove);
	}
	if (!fCursor)
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	else if (hItem)
		ItemDestroyStatList(hItem);
}

extern void ItemCmdBodyLocPutOn(SCMD_ITEM *ptCmd);   __inline void ItemCmdBodyLocPutOn(SCMD_ITEM *ptCmd)
{
	int nCategory;
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

#line 2804
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2891
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2898
		D2ASSERT(hHandItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	}
	ITEMSSetCategory(hHandItem, ptCmd->bBodyLoc);
	hInventory = hUnit->ptInventory;
#line 2905
	D2ASSERT(hInventory);
	nCategory = 3;
	if (ptCmd->bBodyLoc == 11 || ptCmd->bBodyLoc == 12)
		nCategory = 4;
	if (!INVENTORYAddItem(hInventory, hHandItem, nCategory))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hHandItem, ptCmd->bBodyLoc))
		return;
	ItemRecountWornItems(hUnit, TRUE);
	ItemValidateWornItems(hUnit, 0);
	GfxPlayerRevive(hUnit);
	if (ptCmd->bBodyLoc == 4 || ptCmd->bBodyLoc == 5)
	{
		INVENTORYOfferAddDelta(hInventory, hHandItem);
		GfxUnitSetAllModesLoaded(hUnit, 0);
		ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
		ItemSetWeaponClass(hHandItem, ptCmd->bBodyLoc);
		GfxUnitLoadSet(hUnit, 0);
	}
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

static inline void ItemCmdBodyLocToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;

#line 3004
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 3007
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 3009
	D2ASSERT(hInventory);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 3016
	D2ASSERT(hRemove);
#line 3017
	D2ASSERT(hRemove == hItem);
	ITEMSUpdateSet(hUnit, hRemove, 1);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	INVENTORYClearLocSlot(hInventory, ptCmd->bBodyLoc);
	if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3029
			D2ASSERT(hItem);
		}
	}
	else
		ItemChangeModeAndPage(hItem, 0, 0, ptCmd->bMode, FALSE, ptCmd->bPage);
	if (hUnit != UnitGetPlayer())
		return;
	UIInvClearDescAndSelection();
	ITEMSSetCategory(hItem, 0);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBodyLocCursor(SCMD_ITEM *ptCmd)
{
#line 3102
	D2ASSERT(ptCmd);
	if (ITEMSMaskFlags(ptCmd->dwFlags, 64))
		ItemCmdBodyLocPutOn(ptCmd);
	else if (ITEMSMaskFlags(ptCmd->dwFlags, 128))
		ItemCmdBodyLocToCursor(ptCmd);
}

static inline void ItemCmdBodyLocPutOnEx(SCMD_ITEMUNITEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nCategory;

	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 2951
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (ITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hHandItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 2958
		D2ASSERT(hHandItem);
	}
	else
		ItemChangeModeAndPage(hHandItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	ITEMSSetCategory(hHandItem, ptInfo->bCategory);
	hInventory = hUnit->ptInventory;
#line 2965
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
#line 3054
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 3056
	D2ASSERT(hInventory);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, ptInfo->bCategory);
	GfxPlayerRevive(hUnit);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	INVENTORYGetEquipField(hUnit, hInventory, &hItem, ptInfo->bCategory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 3064
	D2ASSERT(hRemove);
#line 3065
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	INVENTORYClearLocSlot(hInventory, ptInfo->bCategory);
	if (ITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 3079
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
#line 3158
	D2ASSERT(hRemove);
#line 3159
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
#line 3177
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 3180
	D2ASSERT(hInventory);
#line 3182
	D2ASSERT(ITEMSTestFlags(ptInfo->dwFlags, ITEM_FLAG_RECREATE));
	GfxPlayerRevive(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
		ItemDestroyWornItem(hUnit, hItem);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, ptInfo->bCategory);
	if (hItem)
		ItemDestroyWornItem(hUnit, hItem);
	hItem = ItemCreateFromUnitMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 3198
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

void __fastcall ItemOnStatEmptyCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hItem;
	UNIT *hUnit;
	UNIT *hCursor;
	DWORD hInventory;

#line 3259
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3262
	D2ASSERT(hItem);
	StatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 3267
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
	if (!ITEMSMaskFlags(ptCmd->dwFlags, 8))
	{
		INVENTORYSetCursorItem(hInventory, 0);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	}
	hCursor = (UNIT *)INVENTORYGetCursorItem(hInventory);
	if (hCursor)
		ItemDestroyStatList(hCursor);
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
#line 3298
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 3301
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

void __fastcall ItemOnTradeUnitItem(SCMD_TRADEITEM *ptCmd)
{
	SCMD_ITEM tItem;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;
	DWORD dwOld;
	DWORD dwNpc;
	DWORD dwGrid;
	DWORD dwOut1, dwOut2;

#line 3322
	D2ASSERT(ptCmd);
	if (ptCmd->bPage == 255)
	{
		ErrorManagerLog("Invalid bpage in file %s\n", D2_THIS_FILE);
		return;
	}
	if (!UINPCMenuGetActiveId(&dwNpc))
		return;
	hUnit = UnitGetFromId(dwNpc, UNIT_MONSTER);
	if (!hUnit)
		return;
	*(SCMD_TRADEITEM *)&tItem = *ptCmd;
	tItem.bMode = 0;
	tItem.dwOwnerId = dwNpc;
	tItem.field_07 = 0;
	memset(tItem.field_32, 0, sizeof(tItem.field_32));
	hInventory = hUnit->ptInventory;
	if (!hInventory)
	{
#line 3356
		ErrorManagerLog("NULL inventory Error at line %d of file %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (ptCmd->bCmd == 57)
	{
		if (!hItem)
			return;
		if (UINPCMenuTestStateSet())
			UIInvClearDescAndSelection();
		else
		{
#line 3373
			ErrorManagerLog("got delete while no menu active at line %d of file %s\n", __LINE__,
				D2_THIS_FILE);
		}
		if (!INVENTORYRemoveItem(hInventory, hItem))
		{
#line 3390
			ErrorManagerLog("NULL hRemove Error of item %x at line %d of file %s\n", hItem, __LINE__,
				D2_THIS_FILE);
			return;
		}
		BYTE bPage = D2CommonITEMSDataGetPage(hItem);
		if (bPage == 255)
		{
#line 3397
			ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
			return;
		}
		dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, bPage);
		INVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
		UISendMouseMove();
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		UINPCMenuOnNpcItemRemoved(ptCmd->dwItemId);
		return;
	}
	if (ptCmd->bPage == 255)
	{
#line 3411
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
	}
	else
	{
		if (!hItem)
		{
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, 0, &tItem, FALSE);
			ITEMSDataSetPage(hItem, ptCmd->bPage);
		}
		else
		{
			dwOld = INVENTORYTestHasItem(hInventory, hItem);
			if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
			{
				UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
				hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, 0, &tItem, FALSE);
				if (!hItem)
				{
#line 3431
					ErrorManagerLog("NULL Error %d at line %d of file %s\n", dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
				if (ptCmd->bPage != D2CommonITEMSDataGetPage(hItem))
				{
#line 3436
					ErrorManagerLog(" Add Error page conflict %d:%d  %dat line %d of file %s\n", ptCmd->bPage, D2CommonITEMSDataGetPage(hItem), dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
			}
			else
			{
				BYTE bPage = ptCmd->bPage;
				ItemChangeModeAndPage(hItem, 0, 0, 0, FALSE, bPage);
			}
		}
		ITEMSDataSetPage(hItem, ptCmd->bPage);

		if (!INVENTORYTestPlaceAt(hInventory, hItem, ptCmd->wX, ptCmd->wY, D2CommonUnitGetInvRecordIndex(hUnit, ptCmd->bPage), &dwOut1, &dwOut2, ptCmd->bPage))
			return;
		ItemAddToInventoryGrid(ptCmd->wX, ptCmd->wY, ptCmd->bPage, hUnit, hItem);
		UINPCMenuSetTradePageRefresh(hUnit);
		ItemDestroyStatList(hItem);
	}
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
#line 3500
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
#line 3516
			ErrorManagerLog("got delete while no menu active at line %d of file %s\n", __LINE__, D2_THIS_FILE);
		}
		if (!INVENTORYRemoveItem(hInventory, hItem))
		{
#line 3533
			ErrorManagerLog("NULL hRemove Error of item %x at line %d of file %s\n", hItem, __LINE__, D2_THIS_FILE);
			return;
		}
		BYTE bPage = D2CommonITEMSDataGetPage(hItem);
		if (bPage == 255)
		{
#line 3540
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
#line 3553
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
#line 3575
					ErrorManagerLog("NULL Error %d at line %d of file %s\n", dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
				if (tInfo.bPage != D2CommonITEMSDataGetPage(hItem))
				{
#line 3580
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

static inline void ItemCmdGridToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	int nMode;
	BYTE bPage;

	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	bPage = D2CommonITEMSDataGetPage(hItem);
	hInventory = hOwner->ptInventory;
#line 3731
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 3733
	D2ASSERT(hRemove);
#line 3734
	D2ASSERT(hRemove == hItem);

	dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, bPage); INVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (ITEMSTestCharmActive(hItem, hOwner))
		ItemRemoveStatsFromUnit(hItem, hOwner, FALSE, TRUE);
	if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3749
		D2ASSERT(hItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	}
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnGridCursor(SCMD_ITEM *ptCmd)
{
	DWORD dwMode;

#line 3811
	D2ASSERT(ptCmd);
	dwMode = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM)->dwMode;
	if (dwMode == 0)
		ItemCmdGridToCursor(ptCmd);
	else if (dwMode == 4)
		ItemOnGridCursorForPutInGrid(ptCmd);
}

static void __fastcall ItemOnGridCursorForPutInGrid(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hHandItem;
	DWORD hInventory;
	DWORD dwGrid, dwY, dwX;
	int nMode;
	BYTE bPage;

#line 3616
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3626
		D2ASSERT(hHandItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	}
	hInventory = hOwner->ptInventory;
#line 3632
	D2ASSERT(hInventory);
	D2CommonUnitSetX(hHandItem, ptCmd->wX);
	D2CommonUnitSetY(hHandItem, ptCmd->wY);
	if (!INVENTORYAddItem(hInventory, hHandItem, 1))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	bPage = D2CommonITEMSDataGetPage(hHandItem);
	if (ptCmd->bPage == 255)
	{
#line 3645
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}

	if (!INVENTORYPlaceItemAt(hInventory, hHandItem, D2CommonUnitGetX(hHandItem), D2CommonUnitGetY(hHandItem), D2CommonUnitGetInvRecordIndex(hOwner, bPage), 1, bPage))
	{
#line 3649
		D2ASSERT(0);
	}
	if (ITEMSTestCharmActive(hHandItem, hOwner))
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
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
#line 3769
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	bPage = D2CommonITEMSDataGetPage(hItem);
	hInventory = hUnit->ptInventory;
#line 3774
	D2ASSERT(hInventory);
	if (ITEMSTestCharmActive(hItem, hUnit))
		ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, TRUE);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 3782
	D2ASSERT(hRemove);
#line 3783
	D2ASSERT(hRemove == hItem);
	dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, bPage);
	INVENTORYRemoveItemAt(hInventory, ptInfo->wX, ptInfo->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (ITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hItem = ItemCreateFromMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 3793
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
#line 3672
	D2ASSERT(hUnit);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (ITEMSMaskFlags(ptInfo->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessageEx(ptCmd, ptInfo, 0, 0, FALSE);
#line 3680
		D2ASSERT(hHandItem);
	}
	else
		ItemChangeModeAndPage(hHandItem, 0, 0, ptInfo->bMode, FALSE, ptInfo->bPage);
	hInventory = hUnit->ptInventory;
#line 3688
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
#line 3701
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	if (!INVENTORYPlaceItemAt(hInventory, hHandItem, D2CommonUnitGetX(hHandItem), D2CommonUnitGetY(hHandItem), D2CommonUnitGetInvRecordIndex(hUnit, bPage), 1, bPage))
	{
#line 3706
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
#line 3834
	D2ASSERT(hItem);
	if (hItem->dwMode == 0)
		ItemCmdGridToCursorEx(ptCmd, &tInfo);
	else if (hItem->dwMode == 4)
		ItemCmdCursorToGridEx(ptCmd, &tInfo);
}

void __fastcall ItemOnToBelt(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	DWORD hInventory;
	BOOL fOwn;
	int nMode;
	BYTE bPage;

#line 3850
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	}
	else
	{
		fOwn = FALSE;
		if (hOwner == UnitGetPlayer())
			fOwn = TRUE;
		hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, fOwn);
	}
	if (hOwner != UnitGetPlayer())
		return;
	D2CommonUnitSetX(hItem, ptCmd->wX);
	D2CommonUnitSetY(hItem, ptCmd->wY);
	hInventory = hOwner->ptInventory;
#line 3871
	D2ASSERT(hInventory);
	if (INVENTORYAddItem(hInventory, hItem, 2))
	{
		INVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem));
		if (ITEMSTestCharmActive(hItem, hOwner))
			ItemAddStatsToUnit(hItem, hOwner, 0, FALSE);
		INVENTORYSetCursorItem(hInventory, 0);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hItem), 1);
	}
	UISendMouseMove();
	ItemDestroyStatList(hItem);
	UINPCMenuOnBeltItemPut(ptCmd->dwItemId);
}

void __fastcall ItemOnToBeltEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 3912
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	if (hItem)
		ItemChangeModeAndPage(hItem, 0, 0, tInfo.bMode, FALSE, tInfo.bPage);
	else
		hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, TRUE);
	D2CommonUnitSetX(hItem, tInfo.wX);
	D2CommonUnitSetY(hItem, tInfo.wY);
	hInventory = hUnit->ptInventory;
#line 3928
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

void __fastcall ItemOnBeltToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hBeltItem;
	UNIT *hRemove;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

#line 3966
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hBeltItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	hInventory = hOwner->ptInventory;
#line 3972
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBeltItem);
	if (!hRemove)
		return;
#line 3980
	D2ASSERT(hRemove == hBeltItem);
	INVENTORYClearBeltSlot(hInventory, ptCmd->wX);
	UIPanelResetBeltHover();
	UIPanelSetBeltBoxHasItem(ptCmd->wX, 0);
	if (ITEMSTestCharmActive(hBeltItem, hOwner))
		ItemRemoveStatsFromUnit(hBeltItem, hOwner, FALSE, TRUE);
	if (!ITEMSMaskFlags(ptCmd->dwFlags, 32))
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hBeltItem, 0, 0, nMode, FALSE, bPage);
		INVENTORYSetCursorItem(hInventory, hBeltItem);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		ItemDestroyStatList(hBeltItem);
		return;
	}
	UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	CursorSetHeldItem(NULL);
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
#line 4019
	D2ASSERT(hUnit);
	hBeltItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
	hInventory = hUnit->ptInventory;
#line 4024
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBeltItem);
	if (!hRemove)
		return;
#line 4033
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

static inline void ItemCmdCursorToBelt(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	bPage = ptCmd->bPage;
	nMode = ptCmd->bMode;
	ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	hInventory = hOwner->ptInventory;
#line 4072
	D2ASSERT(hInventory);
	D2CommonUnitSetX(hItem, ptCmd->wX);
	D2CommonUnitSetY(hItem, ptCmd->wY);
	if (ITEMSTestCharmActive(hItem, hOwner))
		ItemAddStatsToUnit(hItem, hOwner, 0, FALSE);
	if (INVENTORYAddItem(hInventory, hItem, 2))
	{
		if (!INVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem)))
		{
#line 4083
			D2ASSERT(0);
		}
	}
	UISendMouseMove();
	ItemDestroyStatList(hItem);
}

static inline void ItemCmdBeltToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	hInventory = hOwner->ptInventory;
#line 4141
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 4143
	D2ASSERT(hRemove);
#line 4144
	D2ASSERT(hRemove == hItem);
	if (ITEMSTestCharmActive(hItem, hOwner))
		ItemRemoveStatsFromUnit(hItem, hOwner, FALSE, TRUE);
	INVENTORYClearBeltSlot(hInventory, ptCmd->wX);
	bPage = ptCmd->bPage;
	nMode = ptCmd->bMode;
	ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBeltCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hItem;

#line 4199
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 4202
	D2ASSERT(hItem);
	if (hItem->dwMode == 2)
		ItemCmdBeltToCursor(ptCmd);
	else if (hItem->dwMode == 4)
		ItemCmdCursorToBelt(ptCmd);
}

static inline void ItemCmdCursorToBeltEx(SCMD_ITEMEX *ptCmd, ITEMBRIEF *ptInfo)
{
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

	hUnit = UnitGetPlayer();
#line 4101
	D2ASSERT(hUnit);
	hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 4104
	D2ASSERT(hHandItem);
	bPage = ptInfo->bPage;
	nMode = ptInfo->bMode;
	ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	hInventory = hUnit->ptInventory;
#line 4109
	D2ASSERT(hInventory);
	D2CommonUnitSetX(hHandItem, ptInfo->wX);
	D2CommonUnitSetY(hHandItem, ptInfo->wY);
	if (D2CommonITEMSIsA(hHandItem, 13))
		ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	if (INVENTORYAddItem(hInventory, hHandItem, 2))
	{
		if (!INVENTORYPlaceBeltItem(hInventory, hHandItem, D2CommonUnitGetX(hHandItem)))
		{
#line 4122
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
#line 4169
	D2ASSERT(hUnit);
	hItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 4172
	D2ASSERT(hItem);
	hInventory = hUnit->ptInventory;
#line 4175
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 4177
	D2ASSERT(hRemove);
#line 4178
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
#line 4239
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
#line 4253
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

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hItem)
		return;
	if (ptCmd->bStat >= 204 && ptCmd->bStat <= 213)
	{
		hList = StatsGetListWithStateOrFlag(hItem, 0, 64);
		if (hList)
		{
			StatsListSetValueB(hList, ptCmd->bStat, ptCmd->dwValue);
			if (UnitGetPlayer() && hItem->dwMode == 1)
				SkillsUpdateItemSkills(UnitGetPlayer(), hItem, FALSE);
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
#line 4483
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
#line 4503
	D2ASSERT(hItem);
	ITEMSDataSetFlags(hItem, 4, 1);
	CursorSetBuySellItem(hItem, ptCmd->bSpellIcon);
}

void __fastcall ItemOnFlag(SCMD_39 *ptCmd)
{
	UNIT *hItem;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 4516
	D2ASSERT(hItem);
	ITEMSDataSetFlags(hItem, ptCmd->dwMask, ptCmd->dwSet);
}

void __fastcall ItemOnBodyLocToGrid(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	int nMode;
	BYTE bPage;

	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 4526
	D2ASSERT(hUnit);
	dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, 0);
	hInventory = hUnit->ptInventory;
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 4537
	D2ASSERT(hRemove);
#line 4538
	D2ASSERT(hRemove == hItem);
	ITEMSUpdateSet(hUnit, hRemove, 1);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	ItemDestroyStatList(hRemove);
	INVENTORYClearLocSlot(hInventory, ptCmd->bBodyLoc);
	GfxUnitLoadSet(hUnit, 0);
	if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 4553
			D2ASSERT(hItem);
		}
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	}
	if (hUnit != UnitGetPlayer())
		return;
	UIInvClearDescAndSelection();
	if (ptCmd->bBodyLoc == 4)
		sgwRArmClass = 0;
	else if (ptCmd->bBodyLoc == 5)
		sgwLArmClass = 0;
	if (INVENTORYPlaceItemAt(hInventory, hItem, ptCmd->wX, ptCmd->wY, dwGrid, 1, 0))
	{
		if (INVENTORYAddItem(hInventory, hItem, 1))
		{
			ITEMSSetCategory(hItem, 0);
			INVENTORYSetCursorItem(hInventory, 0);
			DWORD hCursorItem;
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
			ItemValidateWornItems(hUnit, 0);
		}
		else
		{
			ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
			return;
		}
	}
	else
	{
#line 4578
		D2ASSERT(0);
	}
	ItemDestroyStatList(hItem);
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
#line 4601
	D2ASSERT(hUnit);
	dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, 0);
	hInventory = hUnit->ptInventory;
#line 4606
	D2ASSERT(hInventory);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, tInfo.bCategory);
#line 4608
	D2ASSERT(hItem);
	GfxPlayerRevive(hUnit);
	INVENTORYOfferRemoveDelta(hInventory, hItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->bLook);
	INVENTORYGetEquipField(hUnit, hInventory, &hItem, tInfo.bCategory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 4614
	D2ASSERT(hRemove);
#line 4615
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
#line 4630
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
#line 4662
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
#line 4678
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

void __fastcall ItemOnToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;

	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 4698
	D2ASSERT(hUnit);
	if (UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM))
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
	hInventory = hUnit->ptInventory;
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
}

void __fastcall ItemOnToCursorEx(SCMD_ITEMEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 8);
	hUnit = UnitGetPlayer();
#line 4724
	D2ASSERT(hUnit);
	if (UnitGetFromId(ptCmd->dwId, UNIT_ITEM))
		UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	hItem = ItemCreateFromMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
	hInventory = hUnit->ptInventory;
#line 4731
	D2ASSERT(hInventory);
	INVENTORYSetCursorItem(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
}

void __fastcall ItemOnToSocket(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;
	DWORD hCtrlInventory;
	WORD wX, wY;
	BYTE bPage;

	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	if (!hUnit)
		return;
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
	{
		bPage = ptCmd->bPage;
		wX = ptCmd->wX;
		wY = ptCmd->wY;
		ItemChangeModeAndPage(hItem, ptCmd->wX, wY, ptCmd->bMode, FALSE, bPage);
	}
	else
		hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
	hInventory = hUnit->ptInventory;
#line 4762
	D2ASSERT(hInventory);
	if (INVENTORYAddItem(hInventory, hItem, 1))
	{
		if (!ITEMSMaskFlags(ptCmd->dwFlags, 8))
		{
			hCtrlInventory = UnitGetPlayer()->ptInventory;
#line 4768
			D2ASSERT(hCtrlInventory);
			INVENTORYSetCursorItem(hCtrlInventory, 0);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hCtrlInventory));
		}
		ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
		StatsUnitRebuildExport(hItem, hUnit);
	}
	if (hItem)
		ItemDestroyStatList(hItem);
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
#line 4810
	D2ASSERT(hInventory);
	if (INVENTORYAddItem(hInventory, hItem, 1))
	{
		if (!ITEMSMaskFlags(tInfo.dwFlags, 8))
		{
			hCtrlInventory = UnitGetPlayer()->ptInventory;
#line 4816
			D2ASSERT(hCtrlInventory);
			INVENTORYSetCursorItem(hCtrlInventory, 0);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hCtrlInventory));
		}
		ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
		StatsUnitRebuildExport(hItem, hUnit);
	}
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnGridToBodyLoc(SCMD_ITEM *ptCmd)
{
	int nCategory;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hGridItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	int nMode;
	BYTE bPage;

	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hInventory = hOwner->ptInventory;
#line 4865
	D2ASSERT(hInventory);
	hGridItem = NULL;
	if (hOwner == hPlayer)
	{
		hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 4869
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
#line 4871
		D2ASSERT(hRemove);
#line 4872
		D2ASSERT(hGridItem == hRemove);
		dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, 0);
		INVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, 0);
		UIInvClearDescAndSelection();
		UISendMouseMove();
	}
	if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 4883
		D2ASSERT(hGridItem);
	}
	else if (!hGridItem)
	{
		hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 4886
		D2ASSERT(hGridItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hGridItem, 0, 0, nMode, FALSE, bPage);
	}
	ITEMSSetCategory(hGridItem, ptCmd->bBodyLoc);
	nCategory = 3;
	if (ptCmd->bBodyLoc == 11 || ptCmd->bBodyLoc == 12)
		nCategory = 4;
	if (!INVENTORYAddItem(hInventory, hGridItem, nCategory))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!ItemForceToBodyLoc(hInventory, hGridItem, ptCmd->bBodyLoc))
		return;
	GfxPlayerRevive(hOwner);
	INVENTORYOfferAddDelta(hInventory, hGridItem);
	GfxUnitLoadSet(hOwner, 0);
	ItemAddStatsToUnit(hGridItem, hOwner, 0, FALSE);
	ItemRecountWornItems(hOwner, TRUE);
	ItemValidateWornItems(hOwner, 1);
	ItemDestroyStatList(hGridItem);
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
#line 4938
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 4941
	D2ASSERT(hInventory);
	hGridItem = NULL;
	if (hUnit == hPlayer)
	{
		hGridItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 4947
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
#line 4949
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
#line 4959
		D2ASSERT(hGridItem);
	}
	else if (!hGridItem)
	{
		hGridItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 4965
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

UNIT *__fastcall ItemOnRemake(SCMD_ITEM *ptCmd)
{
	int nCategory;
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hGridItem;
	UNIT *hBeltItem;
	UNIT *hHandItem;
	DWORD hInventory;
	DWORD dwGrid;

	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hInventory = hOwner->ptInventory;
#line 5031
	D2ASSERT(hInventory);
	hItem = NULL;
	if (hOwner->eType == UNIT_PLAYER)
	{
		if (ptCmd->bMode == 0 && hOwner == hPlayer)
		{
			UNIT *hRemove;

			hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 5039
			D2ASSERT(hGridItem);
			hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
#line 5041
			D2ASSERT(hRemove);
			if (ITEMSTestCharmActive(hRemove, hOwner))
				ItemRemoveStatsFromUnit(hRemove, hOwner, FALSE, TRUE);
			dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, ptCmd->bPage);
			INVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, ptCmd->bPage);
			UIInvClearDescAndSelection();
			UnitDestroyById(hGridItem->dwId, hGridItem->eType);
			if (ptCmd->bPage == 255)
			{
#line 5055
				ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
				return NULL;
			}
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
			ItemAddToInventoryGrid(ptCmd->wX, ptCmd->wY, ptCmd->bPage, hOwner, hItem);
			if (ITEMSTestCharmActive(hRemove, hOwner))
				ItemAddStatsToUnit(hRemove, hOwner, 0, FALSE);
			UISendMouseMove();
		}
		else if (ptCmd->bMode == 1)
		{
			UNIT *hRemove;
			UNIT *hWorn;

			hWorn = (UNIT *)INVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
			if (!hWorn)
			{
				GfxPlayerRevive(hOwner);
				return NULL;
			}
			ItemTakeOffBodyLoc(hOwner, hInventory, &hWorn, ptCmd);
			hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hWorn);
#line 5085
			D2ASSERT(hRemove);
			ITEMSUpdateSet(hOwner, hRemove, 1);
			ItemRemoveStatsFromUnit(hRemove, hOwner, 0, 1);
			INVENTORYClearLocSlot(hInventory, ptCmd->bBodyLoc);
			GfxUnitLoadSet(hOwner, 0);
			UnitDestroyById(hWorn->dwId, hWorn->eType);
			hWorn = NULL;
			if (hOwner == hPlayer)
			{
				UIInvClearDescAndSelection();
				if (ptCmd->bBodyLoc == 4)
					sgwRArmClass = 0;
				else if (ptCmd->bBodyLoc == 5)
					sgwLArmClass = 0;
			}
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
			ITEMSSetCategory(hItem, ptCmd->bBodyLoc);
			nCategory = 3;
			if (ptCmd->bBodyLoc == 11 || ptCmd->bBodyLoc == 12)
				nCategory = 4;
			if (!INVENTORYAddItem(hInventory, hItem, nCategory))
			{
				ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
				return NULL;
			}
			if (!ItemForceToBodyLoc(hInventory, hItem, ptCmd->bBodyLoc))
				return NULL;
			GfxPlayerRevive(hOwner);
			INVENTORYOfferAddDelta(hInventory, hItem);
			GfxUnitSetAllModesLoaded(hOwner, 0);
			if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
				GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
			GfxUnitLoadSet(hOwner, 0);
			if (hOwner == UnitGetPlayer())
			{
				ItemSetWeaponClass(hItem, ptCmd->bBodyLoc);
				if (!ITEMSMaskFlags(ptCmd->dwFlags, 8))
				{
					INVENTORYSetCursorItem(hInventory, 0);
					CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
				}
			}
			ItemAddStatsToUnit(hItem, hOwner, 0, FALSE);
			ItemRecountWornItems(hOwner, TRUE);
			UISendMouseMove();
		}
		else if (ptCmd->bMode == ITEM_MODE_INVBELT && hOwner == hPlayer)
		{
			UNIT *hRemove;

			hBeltItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 5144
			D2ASSERT(hBeltItem);
			hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBeltItem);
#line 5146
			D2ASSERT(hRemove);
#line 5147
			D2ASSERT(hRemove == hBeltItem);
			INVENTORYClearBeltSlot(hInventory, D2CommonUnitGetX(hBeltItem));
			UIPanelResetBeltHover();
			UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hBeltItem), 0);
			if (ITEMSTestCharmActive(hBeltItem, hOwner))
				ItemRemoveStatsFromUnit(hBeltItem, hOwner, FALSE, TRUE);
			UnitDestroyById(hBeltItem->dwId, hBeltItem->eType);
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 5161
			D2ASSERT(ptCmd->bMode == ITEM_MODE_INVBELT);
			D2CommonUnitSetX(hItem, ptCmd->wX);
#line 5163
			D2ASSERT(ptCmd->wX < 16);
			D2CommonUnitSetY(hItem, ptCmd->wY);
			if (INVENTORYAddItem(hInventory, hItem, 2))
			{
				if (!INVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem)))
				{
#line 5169
					D2ASSERT(0);
				}
				if (ITEMSTestCharmActive(hItem, hOwner))
					ItemAddStatsToUnit(hItem, hOwner, 0, FALSE);
				INVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
				UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hItem), 1);
				UISendMouseMove();
				if (ITEMSMaskFlags(ptCmd->dwFlags, 1024))
					GfxUnitAddOverlay(hItem, 70, 2, 0, 0, 0, 0, 0);
			}
			else
			{
#line 5183
				D2FATAL("[RECREATE ITEM BELT] Could not add to inventory!");
			}
		}
		else if (ptCmd->bMode == 4 && hOwner == hPlayer)
		{
			hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 5194
			D2ASSERT(hHandItem);
			UIPanelResetBeltHover();
			UnitDestroyById(hHandItem->dwId, hHandItem->eType);
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
			D2CommonUnitSetX(hItem, ptCmd->wX);
			D2CommonUnitSetY(hItem, ptCmd->wY);
			INVENTORYSetCursorItem(hInventory, hItem);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
			UISendMouseMove();
		}
	}
	if (hItem)
		ItemDestroyStatList(hItem);
	return hItem;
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
#line 5231
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
#line 5233
	D2ASSERT(hInventory);
	hItem = NULL;
	if (hUnit->eType != UNIT_PLAYER)
		return NULL;
	if (hUnit == hPlayer && tInfo.bMode == 0)
	{
		UNIT *hRemove;

		hGridItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 5242
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
#line 5244
		D2ASSERT(hRemove == hGridItem);
		if (ITEMSTestCharmActive(hRemove, hUnit))
			ItemRemoveStatsFromUnit(hRemove, hUnit, FALSE, TRUE);
		dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, tInfo.bPage);
		INVENTORYRemoveItemAt(hInventory, tInfo.wX, tInfo.wY, dwGrid, 1, tInfo.bPage);
		UIInvClearDescAndSelection();
		UnitDestroyById(hGridItem->dwId, hGridItem->eType);
		if (tInfo.bPage == 255)
		{
#line 5258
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
#line 5286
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
#line 5346
		D2ASSERT(hBeltItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBeltItem);
#line 5348
		D2ASSERT(hRemove == hBeltItem);
		INVENTORYClearBeltSlot(hInventory, D2CommonUnitGetX(hBeltItem));
		UIPanelResetBeltHover();
		UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hBeltItem), 0);
		if (ITEMSTestCharmActive(hBeltItem, hUnit))
			ItemRemoveStatsFromUnit(hBeltItem, hUnit, FALSE, TRUE);
		UnitDestroyById(hBeltItem->dwId, hBeltItem->eType);
		hItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 5362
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
#line 5372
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
#line 5392
			D2FATAL("[RECREATE ITEM BELT] Could not add to inventory!");
		}
	}
	else if (hUnit == hPlayer && tInfo.bMode == 4)
	{
		hHandItem = UnitGetFromId(ptCmd->dwId, UNIT_ITEM);
#line 5405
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

#line 5440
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
#line 5503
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

void __fastcall ItemOnRemakeOnCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hNewItem;
	DWORD hInventory;

#line 5531
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 5534
	D2ASSERT(hUnit);
	UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	hNewItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, 4, ptCmd, FALSE);
#line 5537
	D2ASSERT(hNewItem);
	StatsUnitSetValue(hNewItem, 70, 1);
	hInventory = hUnit->ptInventory;
	INVENTORYSetCursorItem(hInventory, hNewItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
}

void __fastcall ItemOnRemakeOnCursorEx(SCMD_ITEMUNITEX *ptCmd)
{
	ITEMBRIEF tInfo;
	UNIT *hUnit;
	UNIT *hNewItem;
	DWORD hInventory;

	ITEM_UNPACK_BRIEF(ptCmd, &tInfo, 13);
	hUnit = UnitGetFromId(ptCmd->dwUnitId, ptCmd->bUnitType);
#line 5557
	D2ASSERT(hUnit);
	UnitDestroyById(ptCmd->dwId, UNIT_ITEM);
	hNewItem = ItemCreateFromUnitMessageEx(ptCmd, &tInfo, 0, 0, FALSE);
#line 5560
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
#line 5586
		D2ASSERT(hInvItem);
		if (INVENTORYNodeGetCategory(hNode) != 3 && (INVENTORYNodeGetCategory(hNode) != 1 || !ITEMSTestCharmActive(hInvItem, ptUnit)))
			continue;
		GfxPlayerRevive(ptUnit);
		INVENTORYOfferRemoveDelta(hInventory, hInvItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hInvItem);
#line 5597
		D2ASSERT(hRemove);
#line 5598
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

