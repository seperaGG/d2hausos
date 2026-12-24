#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\UNIT\\Item.cpp"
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

struct ITEMCHOOSENODE
{
 	int			nIndex;
 	void		*ptStat;
};

static void __fastcall ItemSetLightColor(UNIT *ptUnit);
static void __fastcall ItemSetLightRadius(UNIT *ptUnit);
void __fastcall ItemSetListStatLights(UNIT *ptUnit, DWORD dwItem, DWORD dwClearList);
static UNIT *__fastcall ItemCreateFromMessage(DWORD dwItemId, WORD wClass, WORD wX, WORD wY, DWORD dwMode, SCMD_ITEM *ptCmd, BOOL fOwn);
static void __fastcall ItemRollQualityMods(UNIT *hItem, SCMD_ITEM *ptCmd);
static void __fastcall ItemRecountWornItems(UNIT *hUnit);
static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce);
static void __fastcall ItemAddToInventoryGrid(WORD wX, WORD wY, BYTE bPage, UNIT *hOwner, UNIT *hItem);
static void __fastcall ItemValidateWornItems(UNIT *hUnit, DWORD dwArg);

static struct
{
	ITEMSOUND sgatItemSound[37];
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
		{ 198, 12 },
		{ 199, 12 },
		{ 200, 12 },
		{ 201, 12 },
		{ 204, 12 },
		{ 205, 12 },
		{ 206, 12 },
		{ 207, 12 },
		{ 209, 12 },
		{ 210, 12 },
		{ 213, 12 },
		{ 214, 12 },
		{ 215, 12 },
		{ 216, 12 },
		{ 217, 12 },
		{ 219, 12 },
		{ 220, 12 },
		{ 221, 12 },
		{ 222, 12 },
		{ 223, 14 },
		{ 225, 12 },
		{ 226, 14 },
		{ 228, 12 },
		{ 229, 12 },
		{ 230, 12 },
		{ 231, 10 },
		{ 232, 12 },
		{ 233, 12 },
		{ 234, 12 },
		{ 235, 12 },
		{ 236, 12 },
		{ 237, 12 },
		{ 202, 12 },
		{ 203, 12 },
		{ 211, 12 },
		{ 212, 12 },
	},
	{
		37, 0,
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
	int nRadius;

	nRadius = StatsGetTotalValue(ptUnit, 89) + 13;
	if (dwLight)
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
#line 201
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
	if (!hUnit)
		return;
	if (hUnit->eType != UNIT_MONSTER)
	{
		if (hUnit->eType == UNIT_PLAYER)
			INVENTORYFindEquippedMatch(hUnit->ptInventory);
#line 312
		if (!ITEMSDataTestFlagsDebug(hItem, 256) || dwArg3)
			StatsUnitRemoveDye(hUnit, hItem);
	}
	if (dwClampToMax)
		StatsUnitClampToMax(hUnit);
	ItemSetListStatLights(hUnit, (DWORD)hItem, 0);
}

void __fastcall ItemChangeMode(UNIT *ptUnit, DWORD hRoom, int nX, int nY, int nMode, BOOL fNewItem)
{
	ITEMSTXT *ptItemStats;
	DWORD dwArg;
	DWORD dwInst;

#line 976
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
			SoundInstCreateOrReuse(208, ptUnit, 0, 0, 0);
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
		SoundInstCreateOrReuse(224, NULL, 0, 0, 0);
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		break;
	case 0:
	case 1:
	case 2:
	case 6:
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		break;
	default:
#line 1020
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
#line 1068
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
#line 1094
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

#line 1120
	D2ASSERT(ptCmd);
	hNewItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, ptCmd->bMode, ptCmd, FALSE);
#line 1123
	D2ASSERT(hNewItem);
	ItemDestroyStatList(hNewItem);
}

static inline void ItemInitArmorClass(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD nACValue, nMaxAC;
	int nMinAC;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 385
	D2ASSERT(ptItemStats);
	nMinAC = ptItemStats->minac;
	nMaxAC = ptItemStats->maxac;
	nACValue = ITEM_RANDOM(&hItem->tSeed, nMaxAC - nMinAC) + nMinAC;
#line 390
	D2ASSERT(nACValue <= nMaxAC);
	StatsUnitSetValue(hItem, 31, nACValue);
}

static inline void ItemInitWeaponDamage(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD hList;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 403
	D2ASSERT(ptItemStats);
	StatsUnitSetValue(hItem, 22, ptItemStats->maxdam);
	StatsUnitSetValue(hItem, 21, ptItemStats->mindam);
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

#line 784
	D2ASSERT(ptItem);
	hRoom = 0;
	if (fRoom && (wX || wY))
	{
		hRoom = UnitFindRoom(wX, wY);
		D2ASSERT(hRoom);
	}
	ItemChangeMode(ptItem, hRoom, wX, wY, nMode, FALSE);
	ITEMSDataSetPage(ptItem, bPage);
}

static inline void ItemInitStats(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	ITEMSTXT *ptItemStats;

#line 712
	if (ITEMSGetTypeDebug(hItem) == 4)
	{
		SeedRand(&hItem->tSeed, 100);
		StatsUnitSetValue(hItem, 14, ptCmd->dwQuantity);
	}
	else if (D2CommonITEMSGetQuiver(hItem))
	{
		SeedRand(&hItem->tSeed, 100);
		StatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
	}
	else
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
		if (D2CommonITEMSIsArmor(hItem))
		{
			StatsUnitSetValue(hItem, 20, ptItemStats->block);
			StatsUnitSetValue(hItem, 67, -ptItemStats->speed);
			SeedRand(&hItem->tSeed, 100);
			StatsUnitSetValue(hItem, 72, ptCmd->wDurability);
			StatsUnitSetValue(hItem, 73, ptCmd->wMaxDurability);
			ItemInitArmorClass(hItem);
		}
		else if (D2CommonITEMSIsWeapon(hItem))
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
#line 759
			if (ITEMSGetTypeDebug(hItem) == 11)
				ITEMSRollElixirKind(hItem);
		}
	}
	ITEMSDataSetPage(hItem, ptCmd->bPage);
	ITEMSDataSetModType(hItem, ptCmd->bModType);
	if (D2CommonITEMSGetVarInvGfx(hItem))
	{
		int nVarInvGfx = D2CommonITEMSGetVarInvGfx(hItem);
		ITEMSDataSetGfxIndex(hItem, ITEM_RANDOM(&hItem->tSeed, nVarInvGfx));
	}
	ItemRollQualityMods(hItem, ptCmd);
}

static UNIT *__fastcall ItemCreateFromMessage(DWORD dwItemId, WORD wClass, WORD wX, WORD wY, DWORD dwMode, SCMD_ITEM *ptCmd, BOOL fOwn)
{
	UNIT *hItem;
	DWORD dwSeed;

	hItem = UnitCreateById(dwItemId, wClass, wX, wY, UNIT_ITEM, dwMode);
	if (!hItem)
	{
		hItem = ItemOnRemake(ptCmd);
#line 807
		D2ASSERTMSG(hItem, "Item already exists on the client AND it could not be recreated!");
		return hItem;
	}
	ITEMSDataSetVersion(hItem, ptCmd->wVersion);
	dwSeed = ptCmd->dwInitSeed;
	hItem->dwInitSeed = dwSeed;
	SeedSet(&hItem->tSeed, dwSeed);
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
		dwSeed = ITEMSGetItemSeedValue(hItem);
		SeedSet(ITEMSGetItemSeed(hItem), dwSeed);
		ITEMSDataSetFlags(hItem, 2048, ITEMSMaskFlags(ptCmd->dwFlags, 2048));
#line 837
		D2ASSERT(ptCmd->wLevelId != 0);
		ITEMSSetLevelId(hItem, ptCmd->wLevelId);
	}
#line 841
	if (ITEMSGetTypeDebug(hItem) == 7)
	{
		ITEMSDataSetUniqueOrSetRow(hItem, ptCmd->wUniqueOrSetRow);
		ITEMSSetNameBuffer(hItem, ptCmd->field_32);
		ITEMSDataSetEarLevel(hItem, ptCmd->field_07);
		ITEMSDataSetFlags(hItem, 32768, ITEMSMaskFlags(ptCmd->dwFlags, 32768));
	}
	if (ITEMSMaskFlags(ptCmd->dwFlags, 2))
	{
		ITEMSDataSetFlags(hItem, 2, 0);
#line 853
		if (fOwn && !ITEMSDataTestFlagsDebug(hItem, 16))
			MsgSendCommandDword(55, dwItemId);
	}
	ITEMSDataSetMagicPrefix(hItem, ptCmd->wMagicPrefix);
	ITEMSDataSetMagicSuffix(hItem, ptCmd->wMagicSuffix);
	ItemInitStats(hItem, ptCmd);
	return hItem;
}

static inline void ItemRollQuality(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	ITEMRATIOTXT *ptRatio;
	DWORD hSeed;
	int nChance;
	DWORD i;

	ptRatio = (ITEMRATIOTXT *)ItemTblsGetItemRatio(hItem->dwClassId, GameGetDifficulty());
#line 560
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
		ITEMSModsApply(3, hItem, dwUnique, 0, 0);
	else
#line 459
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
		ITEMSDataSetMagicPrefixAt(hItem, ITEMSChooseMagicAffix(hItem, TRUE, TRUE, TRUE), 0);
	else if (ITEMSDataGetMagicSuffix(hItem) == (DWORD)-1)
	{
		ITEMSDataSetMagicPrefixAt(hItem, ITEMSChooseMagicAffix(hItem, FALSE, TRUE, TRUE), 0);
		if (ITEMSDataGetMagicPrefixAt(hItem, 0) == (DWORD)-1)
			fNeedSuffix = TRUE;
	}
	if (ITEMSDataGetMagicSuffix(hItem) != (DWORD)-1)
		ITEMSDataSetMagicSuffixAt(hItem, ITEMSChooseMagicAffix(hItem, TRUE, TRUE, FALSE), 0);
	else if (ITEMSDataGetMagicPrefix(hItem) == (DWORD)-1)
		ITEMSDataSetMagicSuffixAt(hItem, ITEMSChooseMagicAffix(hItem, fNeedSuffix, TRUE, FALSE), 0);
	if (ITEMSDataGetMagicSuffixAt(hItem, 0) == (DWORD)-1 && ITEMSDataGetMagicPrefixAt(hItem, 0) == (DWORD)-1)
#line 441
		D2FATAL("This is bad! Very bad! Could not create magic item on client!");
	ITEMSAddRandomSkillStatsByType(hItem, nLevel);
}

static inline void __fastcall ItemMakeNormal(UNIT *hItem, int nLevel)
{
#line 507
	switch (ITEMSGetTypeDebug(hItem))
	{
	case 18:
		ItemSetBookSpell(hItem, FALSE);
		break;
	case 22:
		ItemSetBookSpell(hItem, TRUE);
		break;
	default:
		ITEMSAddRandomSkillStatsByType(hItem, nLevel);
		if (ITEMSDataGetVersion(hItem) < 100 && ITEMSGetTypeHasInv(hItem) && !ITEMSGetTypeStackable(hItem) && ITEMSGetTypeGemSockets(hItem))
		{
			void *ptSeed = ITEMSGetItemSeed(hItem);
			SeedRand(ptSeed, 100);
		}
	}
}

static void __fastcall ItemRollQualityMods(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	DWORD eModType;
	DWORD i;

	for (i = 0; i < 3; i++)
		ItemClearMagicAffixes(hItem, i);
	ItemClearRareAffixes(hItem);
#line 616
	D2ASSERT(ITEMSDataGetModType(hItem) != ITEMMODTYPE_ANY);
	ItemRollQuality(hItem, ptCmd);
	eModType = ITEMSDataGetModType(hItem);
#line 623
	if (!ITEMSDataTestFlagsDebug(hItem, 16))
		return;
	switch (eModType)
	{
	case 1:
		ITEMSMakeLowQuality(hItem);
		break;
	case 2:
#line 633
		if (ITEMSGetTypeDebug(hItem) == 40)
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
		ITEMSMakeSet(hItem);
		break;
	default:
#line 667
		D2ASSERT(0);
	}
}

void __fastcall ItemOnSpawnOnCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hGroundItem;
	DWORD hInventory;

#line 1135
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hInventory = hOwner->ptInventory;
	if (hOwner != UnitGetPlayer() || ptCmd->bMode != 4)
		return;
#line 1141
	D2ASSERT(!UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM));
	hGroundItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 4, ptCmd, FALSE);
#line 1144
	D2ASSERT(hGroundItem);
	INVENTORYSetCursorItem(hInventory, hGroundItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
	ItemDestroyStatList(hGroundItem);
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

#line 1158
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
#line 1178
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

void __fastcall ItemOnGround(SCMD_ITEM *ptCmd)
{
	UNIT *hItem;
	UNIT *hPlayer;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwLoc;

#line 1202
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
	{
		switch (hItem->dwMode)
		{
		case 0:
#line 1231
			D2FATAL("[UnitItemPlaceItemGround] This should never happen!\n");
			break;
		case 1:
			hPlayer = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 1209
			D2ASSERT(hPlayer);
#line 1210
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
#line 1220
				D2ASSERT(hRemove == hItem);
				INVENTORYClearLocSlot(hInventory, dwLoc);
				ItemRemoveStatsFromUnit(hRemove, hPlayer, FALSE, TRUE);
			}
			ItemRecountWornItems(hPlayer);
			GfxUnitLoadSet(hPlayer, 0);
		}
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	}
	hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 3, ptCmd, FALSE);
	if (hItem)
		ItemDestroyStatList(hItem);
}

static void __fastcall ItemRecountWornItems(UNIT *hUnit)
{
	DWORD hInventory;
	DWORD hNode, hNext;
	UNIT *hItem;
	DWORD hSkill;
	int nLeft, nRight;

	hInventory = hUnit->ptInventory;
#line 891
	D2ASSERT(hInventory);
	nLeft = -1;
	nRight = -1;
	if (hUnit->eType == UNIT_PLAYER)
	{
		hSkill = UnitGetLeftSkill(hUnit);
		if (hSkill)
#line 902
			nLeft = D2CommonSkillsGetNodeType(hSkill);
		hSkill = UnitGetRightSkill(hUnit);
		if (hSkill)
#line 907
			nRight = D2CommonSkillsGetNodeType(hSkill);
	}
	for (hNode = (DWORD)INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		if (INVENTORYNodeGetCategory(hNode) == 3 && D2CommonITEMSTestEffectsActive(hItem))
		{
#line 924
			D2ASSERT(hItem);
			ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, FALSE);
		}
	}
	for (hNode = (DWORD)INVENTORYGetCategoryListHead(hInventory); hNode; hNode = hNext)
	{
		hNext = D2CommonINVENTORYNodeGetNext(hNode);
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
		if (INVENTORYNodeGetCategory(hNode) == 3 && D2CommonITEMSTestEffectsActive(hItem))
		{
#line 943
			D2ASSERT(hItem);
			ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
			ItemDestroyStatList(hItem);
		}
	}
	StatsUnitClampToMax(hUnit);
	if (hUnit->eType == UNIT_PLAYER)
	{
		if (nLeft != -1)
			SkillsCacheLeftSkillRaw((DWORD)hUnit, nLeft);
		if (nRight != -1)
			SkillsCacheRightSkillRaw((DWORD)hUnit, nRight);
	}
}

static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce)
{
	ITEMSTXT *ptItemStats;
	DWORD ptGemMods;
	UNIT *hWeapon;
	BOOL fJoin;
	DWORD eUnitType;
	DWORD hInventory;

	if (!hUnit)
		return;
#line 221
	if (ITEMSGetTypeDebug(hItem) == 20)
	{
#line 223
		D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 225
		D2ASSERT(ptItemStats);
		ptGemMods = ItemTblsGetGem(ptItemStats->gemoffset);
#line 227
		D2ASSERT(ptGemMods);
		ITEMSModsApply(2, hItem, ptGemMods, D2CommonITEMSGemApplyType(hUnit), 0);
	}
	eUnitType = hUnit->eType;
	if (eUnitType == UNIT_PLAYER)
	{
		hInventory = hUnit->ptInventory;
		hWeapon = (UNIT *)INVENTORYFindEquippedMatch(hInventory);
	}
	if (eUnitType != UNIT_MONSTER)
	{
		if (eUnitType == UNIT_PLAYER && UnitIsBarbarian(hUnit))
		{
			fJoin = TRUE;
			if (hWeapon && hItem != hWeapon && D2CommonITEMSIsWeapon(hItem))
				fJoin = FALSE;
#line 268
			if (!ITEMSDataTestFlagsDebug(hItem, 256) || fForce)
				StatsUnitApplyDye(hUnit, hItem, fJoin);
		}
#line 279
		else if (!ITEMSDataTestFlagsDebug(hItem, 256) || fForce)
			StatsUnitApplyDye(hUnit, hItem, 1);
	}
	ItemSetStatLights(hUnit, (DWORD)hItem);
}

void __fastcall ItemOnToGrid(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hHandItem;
	BOOL fOwn;
	BYTE bArg;

#line 1301
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hHandItem)
	{
		if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 1311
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
#line 1327
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}
	ItemAddToInventoryGrid(ptCmd->wX, ptCmd->wY, ptCmd->bPage, hOwner, hHandItem);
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
#line 1255
	D2ASSERT(hInventory);
	if (!INVENTORYAddItem(hInventory, hItem, 1))
		return;

	if (!INVENTORYPlaceItemAt(hInventory, hItem, D2CommonUnitGetX(hItem), D2CommonUnitGetY(hItem), D2CommonUnitGetInvRecordIndex(hOwner, bPage), 1, bPage))
	{
#line 1258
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

void __fastcall ItemOnGridToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hGridItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	BYTE bPage, bArg;

#line 1355
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hGridItem)
	{
		if (ptCmd->bPage == 1)
			UnitGetPlayer();
#line 1382
		ErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s\n", __LINE__,
			D2_THIS_FILE);
		return;
	}
	hInventory = hOwner->ptInventory;
#line 1386
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
	if (!hRemove)
	{
		if (ptCmd->bPage == 2 && hOwner == UnitGetPlayer())
			return;
#line 1402
		ErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s for item %s\n", __LINE__,
			D2_THIS_FILE, ((ITEMSTXT *)ItemTblsGetItemStats(hGridItem->dwClassId))->name);
		return;
	}
#line 1405
	D2ASSERT(hRemove == hGridItem);
	bPage = D2CommonITEMSDataGetPage(hGridItem);
	dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, bPage);
	INVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (!ITEMSMaskFlags(ptCmd->dwFlags, 32))
	{
		if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 1422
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

void __fastcall ItemOnWornItemsRecount(SCMD_40 *ptCmd)
{
	UNIT *hUnit;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (hUnit)
		ItemRecountWornItems(hUnit);
}

void __fastcall ItemOnWornItemsRetest(SCMD_40 *ptCmd)
{
	UNIT *hUnit;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
	if (hUnit)
		ItemValidateWornItems(hUnit, ptCmd->bField02New);
}

static void __fastcall ItemValidateWornItems(UNIT *hUnit, DWORD dwArg)
{
	DWORD afRemoved[11];
	DWORD hInventory, hInv;
	DWORD hNode;
	DWORD hSkill;
	UNIT *hItem;
	DWORD dwLoc, dwMode;
	DWORD dwLeft, dwRight;
	BOOL fChanged;
	int nChanged;
	int nLife, nMana, nStamina;
	int nMax;
	int i;
	int j;

	fChanged = FALSE;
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
	hSkill = UnitGetLeftSkill(hUnit);
	if (hSkill)
#line 1546
		dwLeft = D2CommonSkillsGetNodeType(hSkill);
	else
		dwLeft = 0;
	hSkill = UnitGetRightSkill(hUnit);
	if (hSkill)
#line 1552
		dwRight = D2CommonSkillsGetNodeType(hSkill);
	else
		dwRight = 0;
	for (i = 0; i < 11; i++)
	{
		afRemoved[i] = 0;
		hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, i);
#line 1566
		if (hItem && !ITEMSDataTestFlagsDebug(hItem, 256)
#line 1568
			&& !ITEMSDataTestFlagsDebug(hItem, 16384))
		{
			ITEMSDataSetFlags(hItem, 16384, 1);
			afRemoved[i] = 1;
			dwLoc = UnitTestEquipSlotConflict(hUnit, hItem);
			dwMode = hItem->dwMode;
			INVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
			if (dwMode == 1)
				ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, TRUE);
			GfxUnitSetTypeModesNotLoaded(hUnit, dwLoc);
		}
	}
	do
	{
		nChanged = 0;
		for (j = 0; j < 11; j++)
		{
			hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, j);
#line 1591
			if (hItem && !ITEMSDataTestFlagsDebug(hItem, 256)
#line 1593
				&& ITEMSDataTestFlagsDebug(hItem, 16384) && D2CommonITEMSTestFitsInventorySpace2(hItem, hUnit, dwArg, 0, 0, 0))
			{
				if (!afRemoved[j])
					fChanged = TRUE;
				else
					afRemoved[j] = 0;
				ITEMSDataSetFlags(hItem, 16384, 0);
				dwLoc = UnitTestEquipSlotConflict(hUnit, hItem);
				hInv = hUnit->ptInventory;
				dwMode = hItem->dwMode;
				INVENTORYOfferRemoveDelta(hInv, hItem);
				GfxUnitSetTypeModesNotLoaded(hUnit, dwLoc);
				if (dwMode == 1 && !StatsTestModifying(hItem))
					ItemAddStatsToUnit(hItem, hUnit, 0, TRUE);
				INVENTORYOfferAddDelta(hInv, hItem);
				nChanged++;
			}
		}
	}
	while (nChanged);
	if (dwLeft)
	{
		hSkill = SkillsFindByKey(hUnit, dwLeft);
		if (hSkill && hSkill != UnitGetLeftSkill(hUnit))
		{
			switch (SkillsTestUsable(hUnit, hSkill))
			{
			case 2:
			case 7:
				break;
			default:
				SkillsCacheLeftSkillRaw((DWORD)hUnit, dwLeft);
			}
		}
	}
	if (dwRight)
	{
		hSkill = SkillsFindByKey(hUnit, dwRight);
		if (hSkill && hSkill != UnitGetRightSkill(hUnit))
		{
			switch (SkillsTestUsable(hUnit, hSkill))
			{
			case 2:
			case 7:
				break;
			default:
				SkillsCacheRightSkillRaw((DWORD)hUnit, dwRight);
			}
		}
	}
	for (hNode = (DWORD)INVENTORYGetCategoryListHead(hInventory); hNode; hNode = D2CommonINVENTORYNodeGetNext(hNode))
	{
		hItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
#line 1643
		if (ITEMSDataTestFlagsDebug(hItem, 256))
			continue;
		if (D2CommonITEMSTestFitsInventorySpace2(hItem, hUnit, dwArg, 0, 0, 0))
		{
#line 1647
			if (ITEMSDataTestFlagsDebug(hItem, 16384))
			{
				ITEMSDataSetFlags(hItem, 16384, 0);
				dwLoc = UnitTestEquipSlotConflict(hUnit, hItem);
				dwMode = hItem->dwMode;
				hInv = hUnit->ptInventory;
				INVENTORYOfferRemoveDelta(hInv, hItem);
				GfxUnitSetTypeModesNotLoaded(hUnit, dwLoc);
				if (dwMode == 1 && !StatsTestModifying(hItem))
					ItemAddStatsToUnit(hItem, hUnit, 0, TRUE);
				INVENTORYOfferAddDelta(hInv, hItem);
			}
		}
#line 1656
		else if (!ITEMSDataTestFlagsDebug(hItem, 16384))
		{
			ITEMSDataSetFlags(hItem, 16384, 1);
			dwLoc = UnitTestEquipSlotConflict(hUnit, hItem);
			dwMode = hItem->dwMode;
			INVENTORYOfferRemoveDelta(hUnit->ptInventory, hItem);
			if (dwMode == 1)
				ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, TRUE);
			GfxUnitSetTypeModesNotLoaded(hUnit, dwLoc);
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

void __fastcall ItemOnToBodyLoc(SCMD_ITEM *ptCmd)
{
	char szText[256];
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hHandItem;
	DWORD hInventory;
	BOOL fOwn;
	WORD wClass;
	BYTE bPlace; 	BYTE bPage;

#line 1728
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
#line 1740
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
#line 1758
	D2ASSERT(hInventory);
	if (!INVENTORYAddItem(hInventory, hHandItem, 3))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!INVENTORYSetLocSlot(hInventory, hHandItem, ptCmd->bBodyLoc))
	{
		wsprintfA(szText, "[INVENTORY ERROR] %s!\n", hHandItem ? "There's an item already on units body location" : "Trying to add a NULL item to body");
		ErrorManagerLog(szText);
		return;
	}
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
			bPlace = ptCmd->bBodyLoc;
			wClass = ITEMSGetWClassIndex(hHandItem);
			if (bPlace == 4)
				sgwRArmClass = wClass;
			else if (bPlace == 5)
				sgwLArmClass = wClass;
			if (!ITEMSMaskFlags(ptCmd->dwFlags, 8))
			{
				INVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
			}
		}
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner);
		ItemValidateWornItems(hOwner, 0);
		UISendMouseMove();
	}
	else
	{
#line 1798
		D2ASSERT(0);
	}
	if (hHandItem)
	{
		ItemDestroyStatList(hHandItem);
		UINPCMenuOnBodyItemPut(ptCmd->dwItemId);
	}
}

void __fastcall ItemOnSwapHands(SCMD_ITEM *ptCmd)
{
	char szText[256];
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hOpposite;
	UNIT *hRemove;
	UNIT *hHandItem;
	DWORD hInventory;
	WORD wClass;
	BYTE bOpposite, bPlace; 	BYTE bPage;

#line 1815
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	bOpposite = ptCmd->bBodyLoc == 5 ? 4 : 5;
	hInventory = hOwner->ptInventory;
	hOpposite = (UNIT *)INVENTORYGetLocSlot(hInventory, bOpposite);
#line 1829
	D2ASSERT(hOpposite);
	GfxPlayerRevive(hOwner);
	INVENTORYOfferRemoveDelta(hInventory, hOpposite);
	GfxUnitSetTypeModesNotLoaded(hOwner, UnitTestEquipSlotConflict(hOwner, hOpposite));
	INVENTORYGetEquipField(hOwner, hInventory, &hOpposite, bOpposite);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hOpposite);
#line 1836
	D2ASSERT(hRemove);
#line 1837
	D2ASSERT(hRemove == hOpposite);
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
#line 1873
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
	if (!INVENTORYAddItem(hInventory, hHandItem, 3))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!INVENTORYSetLocSlot(hInventory, hHandItem, ptCmd->bBodyLoc))
	{
		wsprintfA(szText, "[INVENTORY ERROR] %s!\n", hHandItem ? "There's an item already on units body location" : "Trying to add a NULL item to body");
		ErrorManagerLog(szText);
		return;
	}
	GfxPlayerRevive(hOwner);
	INVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
		GfxUnitLoadSet(hOwner, 0);
		bPlace = ptCmd->bBodyLoc;
		wClass = ITEMSGetWClassIndex(hHandItem);
		if (bPlace == 4)
			sgwRArmClass = wClass;
		else if (bPlace == 5)
			sgwLArmClass = wClass;
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner);
		ItemValidateWornItems(hOwner, 1);
		UISendMouseMove();
	}
	else
	{
#line 1915
		D2ASSERT(0);
	}
	if (hHandItem)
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

#line 1931
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 1935
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 1937
	D2ASSERT(hInventory);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
	if (!hItem)
		return;
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 1952
	D2ASSERT(hRemove);
#line 1953
	D2ASSERT(hRemove == hItem);
	INVENTORYClearLocSlot(hInventory, ptCmd->bBodyLoc);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	ItemRecountWornItems(hUnit);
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
#line 1978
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
#line 1994
		D2ASSERT(hVerify == hRemove);
	}
	if (!fCursor)
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	else if (hItem)
		ItemDestroyStatList(hItem);
}

static inline void ItemCmdBodyLocPutOn(SCMD_ITEM *ptCmd)
{
	char szText[256];
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nMode;
	WORD wClass;
	BYTE bPlace; 	BYTE bPage;

#line 2011
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2014
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2021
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
#line 2028
	D2ASSERT(hInventory);
	if (!INVENTORYAddItem(hInventory, hHandItem, 3))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!INVENTORYSetLocSlot(hInventory, hHandItem, ptCmd->bBodyLoc))
	{
		wsprintfA(szText, "[INVENTORY ERROR] %s!\n", "There's an item already on units body location");
		ErrorManagerLog(szText);
		return;
	}
	GfxPlayerRevive(hUnit);
	INVENTORYOfferAddDelta(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hUnit, 0);
	ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	ItemRecountWornItems(hUnit);
	ItemValidateWornItems(hUnit, 0);
	bPlace = ptCmd->bBodyLoc;
	wClass = ITEMSGetWClassIndex(hHandItem);
	if (bPlace == 4)
		sgwRArmClass = wClass;
	else if (bPlace == 5)
		sgwLArmClass = wClass;
	GfxUnitLoadSet(hUnit, 0);
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

static inline void ItemCmdBodyLocToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;

#line 2066
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2069
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 2071
	D2ASSERT(hInventory);
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 2078
	D2ASSERT(hRemove);
#line 2079
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	INVENTORYClearLocSlot(hInventory, ptCmd->bBodyLoc);
	if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2091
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
#line 2114
	D2ASSERT(ptCmd);
	if (ITEMSMaskFlags(ptCmd->dwFlags, 64))
		ItemCmdBodyLocPutOn(ptCmd);
	else if (ITEMSMaskFlags(ptCmd->dwFlags, 128))
		ItemCmdBodyLocToCursor(ptCmd);
}

void __fastcall ItemOnStatEmptyCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hItem;
	UNIT *hUnit;
	UNIT *hCursor;
	DWORD hInventory;

#line 2250
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2253
	D2ASSERT(hItem);
	StatsUnitSetValue(hItem, 70, ptCmd->dwQuantity);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2258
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

#line 2277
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
#line 2311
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
#line 2328
			ErrorManagerLog("got delete while no menu active at line %d of file %s\n", __LINE__,
				D2_THIS_FILE);
		}
		if (!INVENTORYRemoveItem(hInventory, hItem))
		{
#line 2345
			ErrorManagerLog("NULL hRemove Error of item %x at line %d of file %s\n", hItem, __LINE__,
				D2_THIS_FILE);
			return;
		}
		BYTE bPage = D2CommonITEMSDataGetPage(hItem);
		if (bPage == 255)
		{
#line 2352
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
#line 2366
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
#line 2386
					ErrorManagerLog("NULL Error %d at line %d of file %s\n", dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
				if (ptCmd->bPage != D2CommonITEMSDataGetPage(hItem))
				{
#line 2391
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

static inline void ItemCmdGridToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;
	DWORD dwGrid;
	int nMode;
	BYTE bPage;

	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	bPage = D2CommonITEMSDataGetPage(hItem);
	hInventory = hOwner->ptInventory;
#line 2485
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 2487
	D2ASSERT(hRemove);
#line 2488
	D2ASSERT(hRemove == hItem);

	dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, bPage); INVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2503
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

#line 2521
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

#line 2427
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	if (ITEMSMaskFlags(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2437
		D2ASSERT(hHandItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	}
	hInventory = hOwner->ptInventory;
#line 2443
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
#line 2460
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}

	if (!INVENTORYPlaceItemAt(hInventory, hHandItem, D2CommonUnitGetX(hHandItem), D2CommonUnitGetY(hHandItem), D2CommonUnitGetInvRecordIndex(hOwner, bPage), 1, bPage))
	{
#line 2464
		D2ASSERT(0);
	}
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

void __fastcall ItemOnToBelt(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	DWORD hInventory;
	BOOL fOwn;
	int nMode;
	BYTE bPage;

#line 2536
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
#line 2557
	D2ASSERT(hInventory);
	if (INVENTORYAddItem(hInventory, hItem, 2))
	{
		INVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem));
		INVENTORYSetCursorItem(hInventory, 0);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
		UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hItem), 1);
	}
	UISendMouseMove();
	ItemDestroyStatList(hItem);
	UINPCMenuOnBeltItemPut(ptCmd->dwItemId);
}

void __fastcall ItemOnBeltToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hBeltItem;
	UNIT *hRemove;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

#line 2590
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hBeltItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	hInventory = hOwner->ptInventory;
#line 2596
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBeltItem);
	if (!hRemove)
		return;
#line 2604
	D2ASSERT(hRemove == hBeltItem);
	INVENTORYClearBeltSlot(hInventory, ptCmd->wX);
	UIPanelResetBeltHover();
	UIPanelSetBeltBoxHasItem(ptCmd->wX, 0);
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

static inline void ItemCmdCursorToBelt(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hItem;
	DWORD hInventory;
	int nMode;
	BYTE bPage;

	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	bPage = ptCmd->bPage;
	nMode = ptCmd->bMode;
	ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	hInventory = hOwner->ptInventory;
#line 2643
	D2ASSERT(hInventory);
	D2CommonUnitSetX(hItem, ptCmd->wX);
	D2CommonUnitSetY(hItem, ptCmd->wY);
	if (INVENTORYAddItem(hInventory, hItem, 2))
	{
		if (!INVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem)))
		{
#line 2654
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

	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	hInventory = hOwner->ptInventory;
#line 2675
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 2677
	D2ASSERT(hRemove);
#line 2678
	D2ASSERT(hRemove == hItem);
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

#line 2701
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2704
	D2ASSERT(hItem);
	if (hItem->dwMode == 2)
		ItemCmdBeltToCursor(ptCmd);
	else if (hItem->dwMode == 4)
		ItemCmdCursorToBelt(ptCmd);
}

DWORD __fastcall ItemGetSound(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats(hItem->dwClassId);
#line 2719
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
#line 2733
	D2ASSERT(ptItemStats);
	if (!((WORD)ptItemStats->sound >= sgtItemData.sgawNumItemSounds[0])) {
		dwSound = sgtItemData.sgatItemSound[ptItemStats->sound].dwSound;
		if (dwSound == 226)
			return 227;
		return dwSound != 229 ? dwSound : 0; }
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

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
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
#line 2944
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
#line 2964
	D2ASSERT(hItem);
	ITEMSDataSetFlags(hItem, 4, 1);
	CursorSetBuySellItem(hItem, ptCmd->bSpellIcon);
}

void __fastcall ItemOnFlag(SCMD_39 *ptCmd)
{
	UNIT *hItem;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2977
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
#line 2987
	D2ASSERT(hUnit);
	dwGrid = D2CommonUnitGetInvRecordIndex(hUnit, 0);
	hInventory = hUnit->ptInventory;
	hItem = (UNIT *)INVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hItem);
#line 2998
	D2ASSERT(hRemove);
#line 2999
	D2ASSERT(hRemove == hItem);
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
#line 3014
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
#line 3039
		D2ASSERT(0);
	}
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnCursorItemFree(SCMD_3B *ptCmd)
{
	UNIT *hUnit;
	UNIT *hCursor;
	DWORD hInventory;
	DWORD dwId;

	hUnit = UnitGetFromId(ptCmd->dwId, ptCmd->bType);
#line 3055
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
#line 3075
	D2ASSERT(hUnit);
	if (UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM))
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
	hInventory = hUnit->ptInventory;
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
#line 3111
	D2ASSERT(hInventory);
	if (INVENTORYAddItem(hInventory, hItem, 1))
	{
		if (!ITEMSMaskFlags(ptCmd->dwFlags, 8))
		{
			hCtrlInventory = UnitGetPlayer()->ptInventory;
#line 3117
			D2ASSERT(hCtrlInventory);
			INVENTORYSetCursorItem(hCtrlInventory, 0);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hCtrlInventory));
		}
		ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
		StatsUnitRebuildExport(hUnit);
	}
	if (hItem)
		ItemDestroyStatList(hItem);
}

void __fastcall ItemOnGridToBodyLoc(SCMD_ITEM *ptCmd)
{
	char szText[256];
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
#line 3170
	D2ASSERT(hInventory);
	hGridItem = NULL;
	if (hOwner == hPlayer)
	{
		hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3174
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
#line 3176
		D2ASSERT(hRemove);
#line 3177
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
#line 3188
		D2ASSERT(hGridItem);
	}
	else if (!hGridItem)
	{
		hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3191
		D2ASSERT(hGridItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hGridItem, 0, 0, nMode, FALSE, bPage);
	}
	ITEMSSetCategory(hGridItem, ptCmd->bBodyLoc);
	if (!INVENTORYAddItem(hInventory, hGridItem, 3))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!INVENTORYSetLocSlot(hInventory, hGridItem, ptCmd->bBodyLoc))
	{
		wsprintfA(szText, "[INVENTORY ERROR] %s!\n", "There's an item already on units body location");
		ErrorManagerLog(szText);
		return;
	}
	GfxPlayerRevive(hOwner);
	INVENTORYOfferAddDelta(hInventory, hGridItem);
	GfxUnitLoadSet(hOwner, 0);
	ItemAddStatsToUnit(hGridItem, hOwner, 0, FALSE);
	ItemRecountWornItems(hOwner);
	ItemValidateWornItems(hOwner, 1);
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
	char szText[256];
	UNIT *hPlayer;
	UNIT *hOwner;
	UNIT *hItem;
	UNIT *hGridItem;
	UNIT *hBeltItem;
	UNIT *hHandItem;
	UNIT *hRemove;
	UNIT *hWorn;
	DWORD hInventory;
	DWORD dwGrid;
	WORD wClass;
	BYTE bPlace;

	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hInventory = hOwner->ptInventory;
#line 3258
	D2ASSERT(hInventory);
	hItem = NULL;
	if (hOwner->eType == UNIT_PLAYER)
	{
		if (ptCmd->bMode == 0 && hOwner == hPlayer)
		{
			hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3266
			D2ASSERT(hGridItem);
			hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hGridItem);
#line 3268
			D2ASSERT(hRemove);
			dwGrid = D2CommonUnitGetInvRecordIndex(hOwner, ptCmd->bPage);
			INVENTORYRemoveItemAt(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, ptCmd->bPage);
			UIInvClearDescAndSelection();
			UnitDestroyById(hGridItem->dwId, hGridItem->eType);
			if (ptCmd->bPage == 255)
			{
#line 3282
				ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
				return NULL;
			}
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
			ItemAddToInventoryGrid(ptCmd->wX, ptCmd->wY, ptCmd->bPage, hOwner, hItem);
			UISendMouseMove();
		}
		else if (ptCmd->bMode == 1)
		{
			hWorn = (UNIT *)INVENTORYGetLocSlot(hInventory, ptCmd->bBodyLoc);
			if (!hWorn)
			{
				GfxPlayerRevive(hOwner);
				return NULL;
			}
			ItemTakeOffBodyLoc(hOwner, hInventory, &hWorn, ptCmd);
			hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hWorn);
#line 3312
			D2ASSERT(hRemove);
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
			if (!INVENTORYAddItem(hInventory, hItem, 3))
			{
				ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
				return NULL;
			}
			if (!INVENTORYSetLocSlot(hInventory, hItem, ptCmd->bBodyLoc))
			{
				wsprintfA(szText, "[INVENTORY ERROR] %s!\n", hItem ? "There's an item already on units body location" : "Trying to add a NULL item to body");
				ErrorManagerLog(szText);
				return NULL;
			}
			GfxPlayerRevive(hOwner);
			INVENTORYOfferAddDelta(hInventory, hItem);
			GfxUnitSetAllModesLoaded(hOwner, 0);
			if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
				GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
			GfxUnitLoadSet(hOwner, 0);
			if (hOwner == UnitGetPlayer())
			{
				bPlace = ptCmd->bBodyLoc;
				wClass = ITEMSGetWClassIndex(hItem);
				if (bPlace == 4)
					sgwRArmClass = wClass;
				else if (bPlace == 5)
					sgwLArmClass = wClass;
				if (!ITEMSMaskFlags(ptCmd->dwFlags, 8))
				{
					INVENTORYSetCursorItem(hInventory, 0);
					CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
				}
			}
			ItemAddStatsToUnit(hItem, hOwner, 0, FALSE);
			ItemRecountWornItems(hOwner);
			UISendMouseMove();
		}
		else if (ptCmd->bMode == ITEM_MODE_INVBELT && hOwner == hPlayer)
		{
			hBeltItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3369
			D2ASSERT(hBeltItem);
			hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hBeltItem);
#line 3371
			D2ASSERT(hRemove);
#line 3372
			D2ASSERT(hRemove == hBeltItem);
			INVENTORYClearBeltSlot(hInventory, D2CommonUnitGetX(hBeltItem));
			UIPanelResetBeltHover();
			UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hBeltItem), 0);
			UnitDestroyById(hBeltItem->dwId, hBeltItem->eType);
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3385
			D2ASSERT(ptCmd->bMode == ITEM_MODE_INVBELT);
			D2CommonUnitSetX(hItem, ptCmd->wX);
#line 3387
			D2ASSERT(ptCmd->wX < 16);
			D2CommonUnitSetY(hItem, ptCmd->wY);
			if (INVENTORYAddItem(hInventory, hItem, 2))
			{
				if (!INVENTORYPlaceBeltItem(hInventory, hItem, D2CommonUnitGetX(hItem)))
				{
#line 3391
					D2ASSERT(0);
				}
				INVENTORYSetCursorItem(hInventory, 0);
				CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem(hInventory));
				UIPanelSetBeltBoxHasItem(D2CommonUnitGetX(hItem), 1);
				UISendMouseMove();
				if (ITEMSMaskFlags(ptCmd->dwFlags, 1024))
					GfxUnitAddOverlay(hItem, 70, 2, 0, 0, 0, 0, 0);
			}
			else
			{
#line 3403
				D2FATAL("[RECREATE ITEM BELT] Could not add to inventory!");
			}
		}
		else if (ptCmd->bMode == 4 && hOwner == hPlayer)
		{
			hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3414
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

void __fastcall ItemOnStatListFree(SCMD_6F *ptCmd)
{
	ItemDestroyStatList(UnitGetFromId(ptCmd->dwId, ptCmd->bType));
}

void __fastcall ItemDestroyStatList(UNIT *hItem)
{
	DWORD hList;

#line 3451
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

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hItem)
		return;
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 3514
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
		ItemValidateWornItems(hUnit, 0);
	}
	else if (ptCmd->dwAction == 512)
	{
		ITEMSDataSetFlags(hItem, 256, 0);
		hInventory = hUnit->ptInventory;
		INVENTORYOfferRemoveDelta(hInventory, hItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, dwLook);
		if (dwMode == 1 && !StatsTestModifying(hItem))
			ItemAddStatsToUnit(hItem, hUnit, 0, TRUE);
		INVENTORYOfferAddDelta(hInventory, hItem);
		ItemValidateWornItems(hUnit, 1);
	}
}

void __fastcall ItemOnRemakeOnCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hNewItem;
	DWORD hInventory;

#line 3540
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 3543
	D2ASSERT(hUnit);
	UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	hNewItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, 4, ptCmd, FALSE);
#line 3546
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
		if (INVENTORYNodeGetCategory(hNode) != 3)
			continue;
		hInvItem = (UNIT *)D2CommonINVENTORYNodeGetKeyA(hNode);
#line 3571
		D2ASSERT(hInvItem);
		GfxPlayerRevive(ptUnit);
		INVENTORYOfferRemoveDelta(hInventory, hInvItem);
		hRemove = (UNIT *)INVENTORYRemoveItem(hInventory, hInvItem);
#line 3575
		D2ASSERT(hRemove);
#line 3576
		D2ASSERT(hRemove == hInvItem);
		DWORD dwSlot = INVENTORYFindSlotIndex(hInventory, hInvItem);
		INVENTORYClearLocSlot(hInventory, dwSlot);
		ItemRemoveStatsFromUnit(hRemove, ptUnit, 0, 1);
		ItemRecountWornItems(ptUnit);
	}
	INVENTORYSoftReset(hInventory);
}

