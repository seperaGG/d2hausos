#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\UNIT\\Item.cpp"
#define D2RE_NO_PROGRAM_NEW
#include "D2Client.h"
#include "D2Macros.h"
#include "DataTbls.h"

static WORD sgwRArmClass;
static WORD sgwLArmClass;

static void __fastcall ItemSetLightColor(UNIT *ptUnit);
static void __fastcall ItemChangeModeAndPage(UNIT *ptItem, WORD wX, WORD wY, int nMode, BOOL fRoom, BYTE bPage);
static void __fastcall ItemOnBodyLocCursorForPutOn(SCMD_ITEM *ptCmd);
static void __fastcall ItemOnGridCursorForPutInGrid(SCMD_ITEM *ptCmd);
void __fastcall ItemDestroyStatList(UNIT *hItem);
static void __fastcall ItemOnStatListCallback(DWORD dwUnit, DWORD dwState);

#define NUM_ITEMMODES		7
#define MAX_CHOOSE_LIST		512
#define NUM_ITEMSETS		18
#define ITEM_MODE_INVBELT	2
#define ITEMMODTYPE_ANY		0

#define ITEMSDataGetModType(hItem)   \
	ITEMSDataGetModType_wcbRaw((DWORD)(hItem))
#define ITEMSIsWeapon(hItem)	ITEMSIsWeapon_5Raw((DWORD)(hItem))
#define UnitGetType(hUnit)	((hUnit)->eType)

#define ITEM_RANDOM(ptSeed, dwMax)	((dwMax) ? SeedRand_0fv(ptSeed, dwMax) : 0)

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
static int __fastcall ItemFindBookRow(UNIT *hItem, BOOL fScroll);
static void __fastcall ItemRollRareMods(UNIT *hItem, int nLevel);
static int __fastcall ItemRollMagicSuffix(UNIT *hItem, BOOL fForce, BOOL fApply);
static int __fastcall ItemRollMagicPrefix(UNIT *hItem, BOOL fForce, BOOL fApply);
static void __fastcall ItemRollMagicMods(UNIT *hItem, int nLevel);
static void __fastcall ItemRollSetMods(UNIT *hItem);
static void __fastcall ItemRollHighQualityMods(UNIT *hItem, int nLevel);
static int __fastcall ItemCalcPercentMin(int nValue, int nPercent, int nMin);
static void __fastcall ItemRecountWornItems(UNIT *hUnit);
static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce);
static void __fastcall ItemAddToInventoryGrid(WORD wX, WORD wY, BYTE bPage, UNIT *hOwner, UNIT *hItem);
static void __fastcall ItemValidateWornItems(UNIT *hUnit);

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
	nColor = StatsGetTotalValue_1vv(ptUnit, 90);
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

	nRadius = StatsGetTotalValue_1vv(ptUnit, 89) + 13;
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
			nValue = StatsGetTotalValue_1vv(dwItem, sgtItemData.sgatStatFn[i].nStat);
		else
			nValue = StatsGetTotalValue_1vv(ptUnit, sgtItemData.sgatStatFn[i].nStat);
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
			nValue = StatsGetTotalValue_1vv(dwItem, sgtItemData.sgatStatFn[i].nStat);
		else
		{
			hList = StatsFindListByMask_t0r(ptUnit, 4096);
#line 211
			D2ASSERT(hList);
			nValue = StatsListGetValueA_ax(hList, sgtItemData.sgatStatFn[i].nStat);
		}
		if (nValue && sgtItemData.sgatStatFn[i].pfn08)
		{
			if (dwClearList)
			{
				hOwnList = StatsFindListByMask_t0r(ptUnit, 4096);
				if (hOwnList)
				{
					for (j = 0; j < sgtItemData.sgnStatFns[0]; j++)
					{
						nOld = StatsListGetValueA_ax(hOwnList, sgtItemData.sgatStatFn[j].nStat);
						if (nOld)
							StatsListAddValue_0c3(hOwnList, sgtItemData.sgatStatFn[j].nStat, -nOld);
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
			INVENTORYFindEquippedMatch_6q(hUnit->ptInventory);
		if (!ITEMSDataTestFlags_z4(hItem, 256) || dwArg3)
			StatsUnitRemoveDye_668(hUnit, hItem);
	}
	if (dwClampToMax)
		StatsUnitClampToMax_l6(hUnit);
	ItemSetListStatLights(hUnit, (DWORD)hItem, 0);
}

void __fastcall ItemChangeMode(UNIT *ptUnit, DWORD hRoom, int nX, int nY, int nMode, BOOL fNewItem)
{
	ITEMSTXT *ptItemStats;
	DWORD dwArg;
	DWORD dwInst;

#line 1497
	D2ASSERT(nMode < NUM_ITEMMODES);
	ptUnit->dwMode = nMode;
	UnitRoomLeave_zn1(ptUnit);
	switch (ptUnit->dwMode)
	{
	case 5:
		UnitInitPosition_93(0, ptUnit, hRoom, nX, nY);
		UnitSetCollision_ax(ptUnit, hRoom, nX, nY);
		AddUnitToRoom_4l(ptUnit, hRoom);
		ptUnit->dwFlags0 &= ~CUNITFLAG_02;
		UnitInitModeAnim_4tz(ptUnit);
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(ptUnit->dwClassId);
		if (ptItemStats)
		{
			dwArg = sgtItemData.sgatItemSound[ptItemStats->sound].dwDelay;
			SoundInstCreateOrReuse(208, ptUnit, 0, 0, 0);
			dwInst = SoundInstCreateOrReuse(sgtItemData.sgatItemSound[ptItemStats->sound].dwSound, ptUnit, dwArg, 0, 0);
			SoundInstSetVolume(dwInst, 180);
		}
		break;
	case 3:
		UnitInitPosition_93(0, ptUnit, hRoom, nX, nY);
		UnitSetCollision_ax(ptUnit, hRoom, nX, nY);
		AddUnitToRoom_4l(ptUnit, hRoom);
		ptUnit->dwFlags0 |= CUNITFLAG_02;
		UnitInitModeAnim_4tz(ptUnit);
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
#line 1541
		D2ASSERT(0);
	}
	ptUnit->dwFlags0 = (ptUnit->dwFlags0 & ~12) | CUNITFLAG_20;
	if (fNewItem)
	{
		ITEMSDataSetFlags_grk(ptUnit, 16, 1);
		StatsUnitAllocStats_6bb(ptUnit, 0);
		StatsUnitLinkList_bw(ptUnit, StatsAllocList_67n(0, 64, 0, 4, ptUnit->dwId));
		if (ITEMSGetTypeHasInv_wu0(ptUnit) && !ptUnit->ptInventory)
			ptUnit->ptInventory = INVENTORYCreate_89c(0, ptUnit->dwId, ptUnit->eType, ptUnit->dwClassId, 1);
	}
}

void __fastcall ItemDestroy(UNIT *ptUnit)
{
	DWORD hRoom;

	GfxDestroyUnitInfo(ptUnit);
	if (ITEMSGetTypeHasInv_wu0(ptUnit))
	{
		UnitDestroyInventoryItems(ptUnit, FALSE);
		INVENTORYDestroy_25i(ptUnit->ptInventory);
		ptUnit->ptInventory = 0;
	}
	StatsUnitFreeStats_fyl(ptUnit);
	if (ghAct)
	{
		UnitClearCollision_p8v(ptUnit);
		hRoom = UnitGetPathRoom_018(ptUnit);
		if (UnitRoomTestUnitInRoom_vro(hRoom, ptUnit))
			UnitRoomRemoveUnit_8ei(ptUnit);
	}
}

void __fastcall ItemUpdate(UNIT *ptUnit)
{
#line 1589
	D2ASSERT(ptUnit);
	switch (ptUnit->dwMode)
	{
	case 5:
		if (UnitTestAnimComplete_msu(ptUnit))
		{
			ptUnit->dwMode = 3;
			GfxUnitAddOverlay(ptUnit, 70, 6, 8, 0, 0, 8, 0);
		}
		else
			UnitStepAnimPos_382(ptUnit);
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
#line 1615
		D2ASSERT(0);
	}
}

void __fastcall ItemOnMode(DWORD dwMode, UNIT *ptUnit, DWORD dwArg3, DWORD dwNewMode)
{
	switch (dwMode)
	{
	case 2:
		UnitSetMode_00z(ptUnit, dwNewMode);
		if (dwArg3)
			ptUnit->dwFlags0 |= CUNITFLAG_02;
		else
			ptUnit->dwFlags0 &= ~CUNITFLAG_02;
	}
}

void __fastcall ItemOnSpawn(SCMD_ITEM *ptCmd)
{
	UNIT *hNewItem;

#line 1641
	D2ASSERT(ptCmd);
	hNewItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, ptCmd->bMode, ptCmd, FALSE);
#line 1644
	D2ASSERT(hNewItem);
	ItemDestroyStatList(hNewItem);
}

static inline void ItemInitArmorClass(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD nACValue, nMaxAC;
	int nMinAC;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(hItem->dwClassId);
#line 363
	D2ASSERT(ptItemStats);
	nMinAC = ptItemStats->minac;
	nMaxAC = ptItemStats->maxac;
	nACValue = ITEM_RANDOM(&hItem->tSeed, nMaxAC - nMinAC) + nMinAC;
#line 368
	D2ASSERT(nACValue <= nMaxAC);
	StatsUnitSetValue_wz(hItem, 31, nACValue);
}

static inline void ItemInitWeaponDamage(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD hList;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(hItem->dwClassId);
#line 381
	D2ASSERT(ptItemStats);
	StatsUnitSetValue_wz(hItem, 22, ptItemStats->maxdam);
	StatsUnitSetValue_wz(hItem, 21, ptItemStats->mindam);
	if (ptItemStats->maxmisdam)
	{
		hList = StatsFindListByMask_t0r(hItem, 64);
		StatsListSetValueA_clo(hList, 159, ptItemStats->minmisdam);
		StatsListSetValueA_clo(hList, 160, ptItemStats->maxmisdam);
	}
}

static inline void ItemInitStats(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	ITEMSTXT *ptItemStats;

	if (ITEMSGetType_4qv(hItem) == 4)
	{
		SeedRand_0fv(&hItem->tSeed, 100);
		StatsUnitSetValue_wz(hItem, 14, ptCmd->dwQuantity);
	}
	else if (ITEMSGetType_4qv(hItem) == 5 || ITEMSGetType_4qv(hItem) == 6)
	{
		SeedRand_0fv(&hItem->tSeed, 100);
		StatsUnitSetValue_wz(hItem, 70, ptCmd->dwQuantity);
	}
	else
	{
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(hItem->dwClassId);
		if (ITEMSIsArmor_y0n(hItem))
		{
			StatsUnitSetValue_wz(hItem, 20, ptItemStats->block);
			StatsUnitSetValue_wz(hItem, 67, -ptItemStats->speed);
			SeedRand_0fv(&hItem->tSeed, 100);
			StatsUnitSetValue_wz(hItem, 72, ptCmd->wDurability);
			StatsUnitSetValue_wz(hItem, 73, ptCmd->wMaxDurability);
			ItemInitArmorClass(hItem);
		}
		else if (ITEMSIsWeapon_5(hItem))
		{
			if (ITEMSGetTypeStackable_e3m(hItem))
			{
				SeedRand_0fv(&hItem->tSeed, 100);
				StatsUnitSetValue_wz(hItem, 70, ptCmd->dwQuantity);
			}
			SeedRand_0fv(&hItem->tSeed, 100);
			StatsUnitSetValue_wz(hItem, 72, ptCmd->wDurability);
			StatsUnitSetValue_wz(hItem, 73, ptCmd->wMaxDurability);
			ItemInitWeaponDamage(hItem);
			StatsUnitSetValue_wz(hItem, 68, -ptItemStats->speed);
		}
		else
		{
			if (ITEMSGetTypeStackable_e3m(hItem))
			{
				SeedRand_0fv(&hItem->tSeed, 100);
				StatsUnitSetValue_wz(hItem, 70, ptCmd->dwQuantity);
			}
			else
				StatsUnitSetValue_wz(hItem, 70, ptCmd->dwQuantity);
			if (ITEMSGetType_4qv(hItem) == 11)
				ITEMSRollElixirKind_76w(hItem);
		}
	}
	ITEMSDataSetPage_13b(hItem, ptCmd->bPage);
	ITEMSDataSetModType_1du(hItem, ptCmd->bModType);
	if (ITEMSGetType_4qv(hItem) == 10)
		ITEMSDataSetGfxIndex_5s(hItem, SeedRand_0fv(&hItem->tSeed, 5));
	if (ITEMSGetType_4qv(hItem) == 12)
		ITEMSDataSetGfxIndex_5s(hItem, SeedRand_0fv(&hItem->tSeed, 3));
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
#line 1353
		D2ASSERTMSG(hItem, "Item already exists on the client AND it could not be recreated!");
		return hItem;
	}
	dwSeed = ptCmd->dwInitSeed;
	hItem->dwInitSeed = dwSeed;
	SeedSet_zey(&hItem->tSeed, dwSeed);
	ITEMSDataSetFlags_grk(hItem, 4096, ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 4096));
	ITEMSDataSetFlags_grk(hItem, 256, ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 256));
	ITEMSDataSetFlags_grk(hItem, 16384, ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 16384));
	ITEMSDataSetFlags_grk(hItem, 131072, ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 131072));
	if (!ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 16))
		ITEMSDataSetFlags_grk(hItem, 16, 0);
	else
	{
		ITEMSDataSetFlags_grk(hItem, 16, 1);
		ITEMSSetItemSeedValue_6f(hItem, ptCmd->dwSeedValue);
		dwSeed = ITEMSGetItemSeedValue_g0t(hItem);
		SeedSet_zey(ITEMSGetItemSeed_bd3(hItem), dwSeed);
		ITEMSDataSetFlags_grk(hItem, 2048, ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 2048));
#line 1375
		D2ASSERT(ptCmd->wLevelId != 0);
		ITEMSSetLevelId_nw(hItem, ptCmd->wLevelId);
	}
	if (ITEMSGetType_4qv(hItem) == 7)
	{
		ITEMSDataSetUniqueOrSetRow_01s(hItem, ptCmd->wUniqueOrSetRow);
		ITEMSSetNameBuffer_0qs(hItem, ptCmd->field_32);
		ITEMSDataSetEarLevel_i(hItem, ptCmd->field_07);
		ITEMSDataSetFlags_grk(hItem, 32768, ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 32768));
	}
	if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 2))
	{
		ITEMSDataSetFlags_grk(hItem, 2, 0);
		if (fOwn && !ITEMSDataTestFlags_z4(hItem, 16))
			MsgSendCommandDword(55, dwItemId);
	}
	ITEMSDataSetMagicPrefix_13z(hItem, ptCmd->wMagicPrefix);
	ITEMSDataSetMagicSuffix_hrp(hItem, ptCmd->wMagicSuffix);
	ItemInitStats(hItem, ptCmd);
	return hItem;
}

static inline void ItemChooseListAdd(ITEMCHOOSENODE *ptChooseList, int *pnCount, int nIndex, void *ptStat)
{
#line 399
	D2ASSERT(*pnCount < MAX_CHOOSE_LIST);
	ITEMCHOOSENODE *ptNode = &ptChooseList[*pnCount];
	int nNext = *pnCount + 1;
	ptNode->ptStat = ptStat;
	ptNode->nIndex = nIndex;
	*pnCount = nNext;
}

static inline ITEMCHOOSENODE *ItemChooseListPick(UNIT *hItem, ITEMCHOOSENODE *ptChooseList, int nCount)
{
	int nFindIndex;

	void *t07 = ITEMSGetItemSeed_bd3(hItem);
	nFindIndex = SeedRand_0fv(t07, nCount);
#line 415
	D2ASSERT(nFindIndex < nCount);
	return &ptChooseList[nFindIndex];
}

static inline void ItemRollQuality(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	ITEMRATIOTXT *ptRatio;
	DWORD hSeed;
	int nChance;
	DWORD i;

	ptRatio = (ITEMRATIOTXT *)ItemTblsGetItemRatio_7z(hItem->dwClassId, GameGetDifficulty());
#line 1118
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
		hSeed = (DWORD)ITEMSGetItemSeed_bd3(hItem);
		if (!ITEM_RANDOM(hSeed, nChance))
			break;
	}
}

static int ItemLowQualityDefense(int nDefense)
{
	nDefense = nDefense * 75 / 100;
	if (nDefense <= 0)
		return 1;
	return nDefense;
}

static inline void ItemMakeLowQuality(UNIT *hItem)
{
	COUNTEDDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	DWORD dwCount;
	DWORD hSeed, hList;

	ptDataTblDesc = (COUNTEDDATATBLDESC *)ItemTblsGetLowQualityItemDesc_vc9();
#line 977
	D2ASSERT(ptDataTblDesc);
	dwCount = ptDataTblDesc->dwSize;
	hSeed = (DWORD)ITEMSGetItemSeed_bd3(hItem);
	ITEMSDataSetUniqueOrSetRow_01s(hItem, ITEM_RANDOM(hSeed, dwCount));
	if (ITEMSTestTypeHasDurability_m9(hItem))
		SeedRand_0fv(&hItem->tSeed, 100);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(hItem->dwClassId);
#line 987
	D2ASSERT(ptItemStats);
	hList = StatsFindListByMask_t0r(hItem, 64);
	if (ITEMSIsWeapon_5(hItem))
	{
		StatsUnitSetValue_wz(hItem, 22, ItemCalcPercentMin(StatsUnitGetBaseValue_ebl(hItem, 22), 75, 1));
		StatsUnitSetValue_wz(hItem, 21, ItemCalcPercentMin(StatsUnitGetBaseValue_ebl(hItem, 21), 75, 0));
		if (ITEMSGetTypeThrowable_q70(hItem))
		{
			StatsListSetValueB_lxg(hList, 159, ItemCalcPercentMin(StatsGetTotalValue_1vv(hItem, 159), 75, 0));
			StatsListSetValueB_lxg(hList, 160, ItemCalcPercentMin(StatsGetTotalValue_1vv(hItem, 160), 75, 0));
		}
	}
	else if (ITEMSIsArmor_y0n(hItem))
		StatsUnitSetValue_wz(hItem, 31, ItemLowQualityDefense(StatsUnitGetBaseValue_ebl(hItem, 31)));
}

static inline void ItemMakeUnique(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	DWORD dwUnique;

	ITEMSDataSetUniqueOrSetRow_01s(hItem, -1);
	ITEMSDataSetUniqueOrSetRow_01s(hItem, ptCmd->wUniqueOrSetRow);
	dwUnique = ItemTblsGetUniqueItem_b8q(ITEMSDataGetUniqueOrSetRow_0xv(hItem));
	if (dwUnique)
		ITEMSModsApply_e4z(3, hItem, dwUnique, 0, 0);
	else
#line 842
		D2FATAL("This is bad! Very bad! Server determines modtype!");
}

static void __fastcall ItemClearMagicAffixes(UNIT *hItem, DWORD i)
{
	ITEMSDataSetMagicPrefixAt_8wt(hItem, -1, i);
	ITEMSDataSetMagicSuffixAt_oc(hItem, -1, i);
}

static __inline void __fastcall ItemSetBookSpell(UNIT *hItem, BOOL fScroll)
{
	ITEMSDataSetMagicSuffixAt_oc(hItem, ItemFindBookRow(hItem, fScroll), 0);
}

static __inline void __fastcall ItemClearRareAffixes(UNIT *hItem)
{
	ITEMSDataSetRarePrefix_21v(hItem, -1);
	ITEMSDataSetRareSuffix_16s(hItem, -1);
}

static __inline void __fastcall ItemClearUniqueOrSetRow(UNIT *hItem)
{
	ITEMSDataSetUniqueOrSetRow_01s(hItem, -1);
}

static inline void __fastcall ItemMakeNormal(UNIT *hItem, int nLevel)
{
	switch (ITEMSGetType_4qv(hItem))
	{
	case 18:
		ItemSetBookSpell(hItem, FALSE);
		break;
	case 22:
		ItemSetBookSpell(hItem, TRUE);
		break;
	default:
		ITEMSAddRandomSkillStatsByType_3er(hItem, nLevel);
		if (!ITEMSGetTypeHasInv_wu0(hItem))
			break;
		if (ITEMSGetTypeStackable_e3m(hItem))
			break;
		if (ITEMSIsWeapon_5(hItem) || ITEMSGetType_4qv(hItem) == 2 || ITEMSGetType_4qv(hItem) == 37)
			SeedRand_0fv(ITEMSGetItemSeed_bd3(hItem), 100);
	}
}

static void __fastcall ItemRollQualityMods(UNIT *hItem, SCMD_ITEM *ptCmd)
{
	DWORD eModType;
	DWORD i;

	for (i = 0; i < 3; i++)
		ItemClearMagicAffixes(hItem, i);
	ItemClearRareAffixes(hItem);
#line 1174
	D2ASSERT(ITEMSDataGetModType(hItem) != ITEMMODTYPE_ANY);
	ItemRollQuality(hItem, ptCmd);
	eModType = ITEMSDataGetModType(hItem);
	if (!ITEMSDataTestFlags_z4(hItem, 16))
		return;
	switch (eModType)
	{
	case 1:
		ItemMakeLowQuality(hItem);
		break;
	case 2:
		if (ITEMSGetType_4qv(hItem) == 40)
			ITEMSDataSetUniqueOrSetRow_01s(hItem, ptCmd->wUniqueOrSetRow);
		ItemMakeNormal(hItem, ptCmd->wLevelId);
		break;
	case 3:
		ItemClearUniqueOrSetRow(hItem);
		ItemRollHighQualityMods(hItem, ptCmd->wLevelId);
		break;
	case 6:
		ItemClearRareAffixes(hItem);
		ItemRollRareMods(hItem, ptCmd->wLevelId);
		break;
	case 4:
		ItemRollMagicMods(hItem, ptCmd->wLevelId);
		break;
	case 7:
		ItemMakeUnique(hItem, ptCmd);
		break;
	case 5:
		ItemClearUniqueOrSetRow(hItem);
		ItemRollSetMods(hItem);
		break;
	default:
#line 1225
		D2ASSERT(0);
	}
}

static int __fastcall ItemFindBookRow(UNIT *hItem, BOOL fScroll)
{
	ITEMSTXT *ptItemStats;
	COUNTEDDATATBLDESC *ptBookModsDataTblDesc;
	BOOKSTXT *ptBookMods;
	BOOKSTXT *ptMod;
	int nIndex;
	DWORD i;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(hItem->dwClassId);
#line 639
	D2ASSERT(ptItemStats);
	ptBookModsDataTblDesc = (COUNTEDDATATBLDESC *)ItemTblsGetBookDesc_5d();
#line 641
	D2ASSERT(ptBookModsDataTblDesc);
	ptBookMods = (BOOKSTXT *)ptBookModsDataTblDesc->ptItemMods;
	nIndex = -1;
#line 644
	D2ASSERT(ptBookMods);
	for (i = 0, ptMod = ptBookMods; i < ptBookModsDataTblDesc->dwSize; i++, ptMod++)
	{
#line 647
		D2ASSERT(ptMod);
		if (fScroll)
		{
			if (ptItemStats->code == ptMod->scrollspellcode)
			{
				nIndex = i;
				break;
			}
		}
		else
		{
			if (ptItemStats->code == ptMod->bookspellcode)
			{
				nIndex = i;
				break;
			}
		}
	}
	return nIndex;
}

static inline int ItemChooseRareSuffix(UNIT *hItem)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptDesc;
	RAREAFFIXTXT *ptSuffixMods;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;

	ptDesc = (RAREITEMMODSDATATBLDESC *)ItemTblsGetRareAffixDesc_9l();
	ptSuffixMods = ptDesc->ptSuffixes;
	nBase = ptSuffixMods - ptDesc->ptItemMods;
	nNum = ptDesc->ptPrefixes - ptSuffixMods;
	nCount = 0;
#line 574
	D2ASSERT(ptSuffixMods);
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptSuffixMods[i];
#line 577
		D2ASSERT(ptMod);
		if (ITEMSModsTestRareFits_ain(hItem, ptMod))
			ItemChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
#line 585
	D2ASSERT(nCount);
	ptChooseNode = ItemChooseListPick(hItem, atChooseList, nCount);
#line 588
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

static inline int ItemChooseRarePrefix(UNIT *hItem)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	RAREITEMMODSDATATBLDESC *ptDesc;
	RAREAFFIXTXT *ptPrefixMods;
	RAREAFFIXTXT *ptMod;
	int nBase, nNum, nCount, i;

	ptDesc = (RAREITEMMODSDATATBLDESC *)ItemTblsGetRareAffixDesc_9l();
	ptPrefixMods = ptDesc->ptPrefixes;
	nBase = ptPrefixMods - ptDesc->ptItemMods;
	nNum = &ptDesc->ptItemMods[ptDesc->nSize] - ptPrefixMods;
	nCount = 0;
#line 610
	D2ASSERT(ptPrefixMods);
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptPrefixMods[i];
#line 613
		D2ASSERT(ptMod);
		if (ITEMSModsTestRareFits_ain(hItem, ptMod))
			ItemChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
#line 621
	D2ASSERT(nCount);
	ptChooseNode = ItemChooseListPick(hItem, atChooseList, nCount);
#line 624
	D2ASSERT(ptChooseNode);
	return ptChooseNode->nIndex;
}

static void __fastcall ItemRollRareMods(UNIT *hItem, int nLevel)
{
	DWORD hSeed;
	DWORD dwSide;
	int nPrefix, nSuffix, nPrefixes, nSuffixes, nMods, nMod, nOld, j;

	nPrefix = ItemChooseRarePrefix(hItem);
	nSuffix = ItemChooseRareSuffix(hItem);
	if (nPrefix == -1 || nSuffix == -1)
		return;
	ITEMSDataSetRarePrefix_21v(hItem, nPrefix);
	ITEMSDataSetRareSuffix_16s(hItem, nSuffix);
	nPrefixes = 0;
	nSuffixes = 0;
	hSeed = (DWORD)ITEMSGetItemSeed_bd3(hItem);
	for (nMods = SeedRand_0fv(hSeed, 3) + 4; nMods; nMods--)
	{
		dwSide = SeedNext_c45(hSeed) & 1;
		if (nPrefixes != 3 && (nSuffixes == 3 || !dwSide))
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ItemRollMagicPrefix(hItem, TRUE, FALSE);
				fSame = FALSE;
				for (j = 0; j < 3; j++)
				{
					nOld = ITEMSDataGetMagicPrefixAt_jz(hItem, j);
					if (nOld != -1)
					{
						MAGICAFFIXTXT *ptOld, *ptNew;

						ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix_y7f(nOld);
						ptNew = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix_y7f(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicPrefixAt_8wt(hItem, -1, nPrefixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicPrefixAt_8wt(hItem, nMod, nPrefixes);
					nPrefixes++;
					break;
				}
			}
		}
		else
		{
			int nTries;
			BOOL fSame;

			nTries = 0;
			for (;;)
			{
				nMod = ItemRollMagicSuffix(hItem, TRUE, FALSE);
				fSame = FALSE;
				for (j = 0; j < 3; j++)
				{
					nOld = ITEMSDataGetMagicSuffixAt_v0k(hItem, j);
					if (nOld != -1)
					{
						MAGICAFFIXTXT *ptOld, *ptNew;

						ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix_y7f(nOld);
						ptNew = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix_y7f(nMod);
						if (nMod == nOld || ptNew->group == ptOld->group)
							fSame = TRUE;
					}
				}
				if (fSame)
				{
					if (nTries++ > 250)
					{
						ITEMSDataSetMagicSuffixAt_oc(hItem, -1, nSuffixes);
						break;
					}
				}
				else
				{
					ITEMSDataSetMagicSuffixAt_oc(hItem, nMod, nSuffixes);
					nSuffixes++;
					break;
				}
			}
		}
	}
	for (j = 0; j < 3; j++)
	{
		nOld = ITEMSDataGetMagicPrefixAt_jz(hItem, j);
		if (nOld != -1)
		{
			MAGICAFFIXTXT *ptOld;

			ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix_y7f(nOld);
			ITEMSModsApply_e4z(0, hItem, ptOld, 0, 0);
		}
		nOld = ITEMSDataGetMagicSuffixAt_v0k(hItem, j);
		if (nOld != -1)
		{
			MAGICAFFIXTXT *ptOld;

			ptOld = (MAGICAFFIXTXT *)ItemTblsGetMagicAffix_y7f(nOld);
			ITEMSModsApply_e4z(0, hItem, ptOld, 0, 0);
		}
	}
	ITEMSAddRandomSkillStatsByType_3er(hItem, nLevel);
}

static int __fastcall ItemRollMagicSuffix(UNIT *hItem, BOOL fForce, BOOL fApply)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	MAGICITEMMODSDATATBLDESC *ptDesc;
	MAGICAFFIXTXT *ptSuffixMods;
	MAGICAFFIXTXT *ptMod;
	int nBase, nNum, nCount, nLevel, nIndex, nForced, i;
	BOOL fFound;
	D2SEED *ptSeed;

	ptDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc_qt();
	nBase = ptDesc->ptSuffixes - ptDesc->ptItemMods;
	nCount = 0;
	nNum = ptDesc->ptPrefixes - ptDesc->ptSuffixes;
	nIndex = -1;
	ptSeed = (D2SEED *)ITEMSGetItemSeed_bd3(hItem);
	if (SeedRand_0fv(ptSeed, 2) || fForce)
	{
	nLevel = ITEMSGetLevelId_dr(hItem);
	ptSuffixMods = ptDesc->ptSuffixes;
#line 439
	D2ASSERT(ptSuffixMods);
	for (i = 0; i < nNum; i++)
	{
		ptMod = &ptSuffixMods[i];
#line 442
		D2ASSERT(ptMod);
		if (ptMod->level <= nLevel + 2 && ptMod->spawnable && ITEMSModsTestMagicFits_ug(hItem, ptMod))
			ItemChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
	}
	if (nCount <= 0)
		return -1;
	{
		ptChooseNode = ItemChooseListPick(hItem, atChooseList, nCount);
#line 459
		D2ASSERT(ptChooseNode);
		nIndex = ptChooseNode->nIndex;
		nForced = ITEMSDataGetMagicSuffix_cu0(hItem);
		if (nForced != -1)
		{
			ITEMCHOOSENODE *ptNode;

			fFound = FALSE;
			for (i = 0; i < nCount; i++)
			{
				ptNode = &atChooseList[i];
				if (ptNode->nIndex == nForced)
				{
					fFound = TRUE;
					break;
				}
			}
#line 478
			D2ASSERT(fFound);
			ptChooseNode = ptNode;
			nIndex = ptChooseNode->nIndex;
			ITEMSDataSetMagicSuffix_hrp(hItem, nIndex); }
		if (fApply)
			ITEMSModsApply_e4z(0, hItem, ptChooseNode->ptStat, 0, 0);
	}
	}
	return nIndex;
}

static int __fastcall ItemRollMagicPrefix(UNIT *hItem, BOOL fForce, BOOL fApply)
{
	ITEMCHOOSENODE atChooseList[MAX_CHOOSE_LIST];
	ITEMCHOOSENODE *ptChooseNode;
	MAGICITEMMODSDATATBLDESC *ptDesc;
	MAGICAFFIXTXT *ptPrefixMods;
	MAGICAFFIXTXT *ptMod;
	int nBase, nNum, nIndex, nCount, nLevel, nForced, i;
	BOOL fFound;
	D2SEED *ptSeed;

	ptDesc = (MAGICITEMMODSDATATBLDESC *)ItemTblsGetMagicAffixDesc_qt();
	nBase = ptDesc->ptPrefixes - ptDesc->ptItemMods;
	nNum = &ptDesc->ptItemMods[ptDesc->nSize] - ptDesc->ptPrefixes;
	nIndex = -1;
	nCount = 0;
	ptSeed = (D2SEED *)ITEMSGetItemSeed_bd3(hItem);
	if (SeedRand_0fv(ptSeed, 2) || fForce)
	{
		nLevel = ITEMSGetLevelId_dr(hItem);
		ptPrefixMods = ptDesc->ptPrefixes;
#line 508
		D2ASSERT(ptPrefixMods);
		for (i = 0, ptMod = ptPrefixMods; i < nNum; i++, ptMod++)
		{
#line 511
			D2ASSERT(ptMod);
			if (ptMod->level <= nLevel + 2 && ptMod->spawnable && ITEMSModsTestMagicFits_ug(hItem, ptMod))
				ItemChooseListAdd(atChooseList, &nCount, nBase + i, ptMod);
		}
		if (nCount <= 0)
			return nIndex;
		ptChooseNode = ItemChooseListPick(hItem, atChooseList, nCount);
#line 528
		D2ASSERT(ptChooseNode);
		nIndex = ptChooseNode->nIndex;
		nForced = ITEMSDataGetMagicPrefix_h43(hItem);
		if (nForced != -1)
		{
			ITEMCHOOSENODE *ptNode;

			fFound = FALSE;
			for (i = 0; i < nCount; i++)
			{
				ptNode = &atChooseList[i];
				if (ptNode->nIndex == nForced)
				{
					fFound = TRUE;
					break;
				}
			}
#line 547
			D2ASSERT(fFound);
			ptChooseNode = ptNode;
			nIndex = ptChooseNode->nIndex;
			ITEMSDataSetMagicPrefix_13z(hItem, nIndex);
		}
		if (fApply)
			ITEMSModsApply_e4z(0, hItem, ptChooseNode->ptStat, 0, 0);
	}
	return nIndex;
}

static void __fastcall ItemRollMagicMods(UNIT *hItem, int nLevel)
{
	BOOL fNeedSuffix;

	fNeedSuffix = FALSE;
	if (ITEMSDataGetMagicPrefix_h43(hItem) != (DWORD)-1)
		ITEMSDataSetMagicPrefixAt_8wt(hItem, ItemRollMagicPrefix(hItem, TRUE, TRUE), 0);
	else if (ITEMSDataGetMagicSuffix_cu0(hItem) == (DWORD)-1)
	{
		ITEMSDataSetMagicPrefixAt_8wt(hItem, ItemRollMagicPrefix(hItem, FALSE, TRUE), 0);
		if (ITEMSDataGetMagicPrefixAt_jz(hItem, 0) == (DWORD)-1)
			fNeedSuffix = TRUE;
	}
	if (ITEMSDataGetMagicSuffix_cu0(hItem) != (DWORD)-1)
		ITEMSDataSetMagicSuffixAt_oc(hItem, ItemRollMagicSuffix(hItem, TRUE, TRUE), 0);
	else if (ITEMSDataGetMagicPrefix_h43(hItem) == (DWORD)-1)
		ITEMSDataSetMagicSuffixAt_oc(hItem, ItemRollMagicSuffix(hItem, fNeedSuffix, TRUE), 0);
	if (ITEMSDataGetMagicSuffixAt_v0k(hItem, 0) == (DWORD)-1 && ITEMSDataGetMagicPrefixAt_jz(hItem, 0) == (DWORD)-1)
#line 824
		D2FATAL("This is bad! Very bad! Could not create magic item on client!");
	ITEMSAddRandomSkillStatsByType_3er(hItem, nLevel);
}

static void __fastcall ItemRollSetMods(UNIT *hItem)
{
	SETITEMMODSDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	SETITEMSTXT *ptSetMods;
	SETITEMINFO *ptSetInfo;
	DWORD hSeed;
	DWORD dwStart, dwSize, i, j;
	int nSet, nItem, nIndex;

	ptDataTblDesc = (SETITEMMODSDATATBLDESC *)ItemTblsGetSetItemDesc_pg();
#line 854
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(hItem->dwClassId);
#line 857
	D2ASSERT(ptItemStats);
#line 859
	D2ASSERT(ptDataTblDesc->nSize <= NUM_ITEMSETS);
	dwSize = ptDataTblDesc->nSize;
	hSeed = (DWORD)ITEMSGetItemSeed_bd3(hItem);
	dwStart = ITEM_RANDOM(hSeed, dwSize);
	nItem = -1;
	nSet = -1;
	for (i = 0; i < ptDataTblDesc->nSize; i++)
	{
		nIndex = (i + dwStart) % ptDataTblDesc->nSize;
		ptSetMods = (SETITEMSTXT *)ItemTblsGetSetItem_sat(nIndex);
#line 874
		D2ASSERT(ptSetMods);
		for (j = 0, ptSetInfo = (SETITEMINFO *)&ptSetMods->item1; j < 6; j++, ptSetInfo++)
		{
#line 878
			D2ASSERT(ptSetInfo);
			if (ptItemStats->code == ptSetInfo->item)
			{
				nItem = j;
				nSet = nIndex;
				break;
			}
		}
	}
	if (nItem != -1)
	{
		ITEMSDataSetUniqueOrSetRow_01s(hItem, nSet);
		DWORD hSetItem = ItemTblsGetSetItem_sat(nSet);
		ITEMSModsApply_e4z(4, hItem, hSetItem, nItem, 0);
		return;
	}
#line 897
	D2FATAL("This is bad! Very bad! Server determines modtype!");
}

static BOOL ItemAnyUntried(const BYTE *pbTried, int nCount)
{
	int j;

	for (j = 0; j < nCount; j++)
	{
		if (!pbTried[j])
			return TRUE;
	}
	return FALSE;
}

static void __fastcall ItemRollHighQualityMods(UNIT *hItem, int nLevel)
{
	int nCount, nIndex;
	BYTE *pbTried;
	COUNTEDDATATBLDESC *ptDataTblDesc;
	ITEMSTXT *ptItemStats;
	QUALITYITEMSTXT *ptHiqualityMods;
	BYTE abTried[10];
	DWORD hSeed;

	ptDataTblDesc = (COUNTEDDATATBLDESC *)ItemTblsGetQualityItemDesc_wbg();
#line 909
	D2ASSERT(ptDataTblDesc);
	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(hItem->dwClassId);
#line 912
	D2ASSERT(ptItemStats);
	nCount = ptDataTblDesc->dwSize;
	memset(abTried, 0, sizeof(abTried));
	if (ITEMSGetTypeThrowable_q70(hItem) || ptItemStats->nodurability)
		nCount = 4;
	for (;;)
	{
		hSeed = (DWORD)ITEMSGetItemSeed_bd3(hItem);
		nIndex = ITEM_RANDOM(hSeed, nCount);
		pbTried = &abTried[nIndex];
		if (*pbTried)
			continue;
		ptHiqualityMods = (QUALITYITEMSTXT *)ItemTblsGetQualityItem_znw(nIndex);
#line 930
		D2ASSERT(ptHiqualityMods);
		if (ITEMSModsTestQualityFits_jb(hItem, ptHiqualityMods))
			break;
		*pbTried = 1;
		if (!ItemAnyUntried(abTried, nCount))
#line 955
			D2FATAL("This is bad! Very bad! Server determines modtype!");
	}
	ITEMSDataSetUniqueOrSetRow_01s(hItem, nIndex);
	ITEMSModsApply_e4z(1, hItem, ptHiqualityMods, 0, 0);
	ITEMSAddRandomSkillStatsByType_3er(hItem, nLevel);
}

static int __fastcall ItemCalcPercentMin(int nValue, int nPercent, int nMin)
{
	int nResult = nValue * nPercent / 100;

	if (nResult < nMin)
		return nMin;
	return nResult;
}

void __fastcall ItemOnSpawnOnCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hGroundItem;
	DWORD hInventory;

#line 1656
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hInventory = hOwner->ptInventory;
	if (hOwner != UnitGetPlayer() || ptCmd->bMode != 4)
		return;
#line 1662
	D2ASSERT(!UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM));
	hGroundItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 4, ptCmd, FALSE);
#line 1665
	D2ASSERT(hGroundItem);
	INVENTORYSetCursorItem_jxd(hInventory, hGroundItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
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

#line 1679
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
	{
		hInventory = hOwner->ptInventory;
		hCursorItem = (UNIT *)INVENTORYGetCursorItem_nkc(hInventory);
		if (hCursorItem && hCursorItem == hItem)
		{
			INVENTORYSetCursorItem_jxd(hInventory, 0);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
		}
		if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, ptCmd->wX, ptCmd->wY, 5, ptCmd, FALSE);
#line 1699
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
			ITEMSDataSetPage_13b(hItem, bArg);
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

#line 1723
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hItem)
	{
		switch (hItem->dwMode)
		{
		case 0:
#line 1751
			D2FATAL("[UnitItemPlaceItemGround] Please tell Jon Morin!\n");
			break;
		case 1:
			hPlayer = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 1730
			D2ASSERT(hPlayer);
#line 1731
			D2ASSERT(UnitGetType(hPlayer) == UNIT_PLAYER);
			hInventory = hPlayer->ptInventory;
			GfxPlayerRevive(hPlayer);
			INVENTORYOfferRemoveDelta_nrf(hInventory, hItem);
			GfxUnitSetTypeModesNotLoaded(hPlayer, UnitTestEquipSlotConflict_guw(hPlayer, hItem));
			dwLoc = ITEMSGetCategory_c9(hItem);
			INVENTORYGetEquipField_y6y(hPlayer, hInventory, &hItem, dwLoc);
			hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hItem);
			if (hRemove)
			{
#line 1741
				D2ASSERT(hRemove == hItem);
				INVENTORYClearLocSlot_ft(hInventory, dwLoc);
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
#line 1412
	D2ASSERT(hInventory);
	nLeft = -1;
	nRight = -1;
	if (hUnit->eType == UNIT_PLAYER)
	{
		hSkill = UnitGetLeftSkill_nk(hUnit);
		if (hSkill)
			nLeft = SkillsGetNodeType_6k(hSkill);
		hSkill = UnitGetRightSkill_djr(hUnit);
		if (hSkill)
			nRight = SkillsGetNodeType_6k(hSkill);
	}
	for (hNode = (DWORD)INVENTORYGetCategoryListHead_3rh(hInventory); hNode; hNode = hNext)
	{
		hNext = INVENTORYNodeGetNext_0t(hNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA_omb(hNode);
		if (INVENTORYNodeGetCategory_26r(hNode) == 3 && ITEMSTestEffectsActive_00l(hItem))
		{
#line 1445
			D2ASSERT(hItem);
			ItemRemoveStatsFromUnit(hItem, hUnit, FALSE, FALSE);
		}
	}
	for (hNode = (DWORD)INVENTORYGetCategoryListHead_3rh(hInventory); hNode; hNode = hNext)
	{
		hNext = INVENTORYNodeGetNext_0t(hNode);
		hItem = (UNIT *)INVENTORYNodeGetKeyA_omb(hNode);
		if (INVENTORYNodeGetCategory_26r(hNode) == 3 && ITEMSTestEffectsActive_00l(hItem))
		{
#line 1464
			D2ASSERT(hItem);
			ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
			ItemDestroyStatList(hItem);
		}
	}
	StatsUnitClampToMax_l6(hUnit);
	if (hUnit->eType == UNIT_PLAYER)
	{
		if (nLeft != -1)
			SkillsCacheLeftSkill_ufRaw((DWORD)hUnit, nLeft);
		if (nRight != -1)
			SkillsCacheRightSkill_yvRaw((DWORD)hUnit, nRight);
	}
}

static void __fastcall ItemAddStatsToUnit(UNIT *hItem, UNIT *hUnit, DWORD dwUnused3, BOOL fForce)
{
	ITEMSTXT *ptItemStats;
	DWORD ptGemMods;
	UNIT *hWeapon;
	DWORD dwType;
	DWORD dwKind;
	BOOL fJoin;
	DWORD eUnitType;
	DWORD hInventory;

	if (!hUnit)
		return;
	if (ITEMSGetType_4qv(hItem) == 20)
	{
#line 233
		D2ASSERT(UnitGetType(hUnit) == UNIT_ITEM);
		ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(hItem->dwClassId);
#line 235
		D2ASSERT(ptItemStats);
		ptGemMods = ItemTblsGetGem_28(ptItemStats->gemoffset);
#line 237
		D2ASSERT(ptGemMods);
		dwType = ITEMSGetType_4qv(hUnit);
		if (ITEMSIsWeapon_5(hUnit))
			dwKind = 0;
		else if (dwType == 37)
			dwKind = 1;
		else if (dwType == 2)
			dwKind = 2;
		else
		{
#line 248
			D2ASSERT(0);
		}
		ITEMSModsApply_e4z(2, hItem, ptGemMods, dwKind, 0);
	}
	eUnitType = hUnit->eType;
	if (eUnitType == UNIT_PLAYER)
	{
		hInventory = hUnit->ptInventory;
		hWeapon = (UNIT *)INVENTORYFindEquippedMatch_6q(hInventory);
	}
	if (eUnitType != UNIT_MONSTER)
	{
		if (eUnitType == UNIT_PLAYER && hUnit->dwClassId == 4)
		{
			fJoin = TRUE;
			if (hItem != hWeapon && ITEMSIsWeapon_5(hItem))
				fJoin = FALSE;
			if (!ITEMSDataTestFlags_z4(hItem, 256) || fForce)
				StatsUnitApplyDye_t2(hUnit, hItem, fJoin);
		}
		else if (!ITEMSDataTestFlags_z4(hItem, 256) || fForce)
			StatsUnitApplyDye_t2(hUnit, hItem, 1);
	}
	ItemSetStatLights(hUnit, (DWORD)hItem);
}

void __fastcall ItemOnToGrid(SCMD_ITEM *ptCmd)
{
	UNIT *hOwner;
	UNIT *hHandItem;
	BOOL fOwn;
	BYTE bArg;

#line 1821
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hHandItem)
	{
		if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 1831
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
#line 1847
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

	UnitSetX_ar(hItem, wX);
	UnitSetY_6n(hItem, wY);
	hInventory = hOwner->ptInventory;
#line 1775
	D2ASSERT(hInventory);
	if (!INVENTORYAddItem_6wn(hInventory, hItem, 1))
		return;

	if (!INVENTORYPlaceItemAt_6j(hInventory, hItem, UnitGetX_ypi(hItem), UnitGetY_a1(hItem), UnitGetInvRecordIndex_ki(hOwner, bPage), 1, bPage))
	{
#line 1778
		ErrorManagerLog("sUnitItemInsertItemInvGridBase failed at %d in %s\n", __LINE__, D2_THIS_FILE);
		return;
	}
	if (hOwner == UnitGetPlayer())
	{
		if (bPage == 1)
			SoundInstCreateOrReuse(ItemGetSound(hItem), NULL, 0, 0, 0);
		else
		{
			INVENTORYSetCursorItem_jxd(hInventory, 0);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
		}
	}
	if (hOwner == UnitGetPlayer() && bPage == 3)
	{
		ptRow = (ITEMSTXT *)ItemTblsGetItemStats_wb2(hItem->dwClassId);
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

#line 1875
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (!hGridItem)
	{
		if (ptCmd->bPage == 1)
			UnitGetPlayer();
#line 1902
		ErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s\n", __LINE__,
			D2_THIS_FILE);
		return;
	}
	hInventory = hOwner->ptInventory;
#line 1906
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hGridItem);
	if (!hRemove)
	{
		if (ptCmd->bPage == 2 && hOwner == UnitGetPlayer())
			return;
#line 1922
		ErrorManagerLog("UnitItemRemoveItemInvGrid failed at line %d in file %s for item %s\n", __LINE__,
			D2_THIS_FILE, ((ITEMSTXT *)ItemTblsGetItemStats_wb2(hGridItem->dwClassId))->name);
		return;
	}
#line 1925
	D2ASSERT(hRemove == hGridItem);
	bPage = ITEMSDataGetPage_7vn(hGridItem);
	dwGrid = UnitGetInvRecordIndex_ki(hOwner, bPage);
	INVENTORYRemoveItemAt_2vn(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (!ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 32))
	{
		if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 1942
			D2ASSERT(hGridItem);
		}
		else
		{
			bArg = ptCmd->bPage;
			ItemChangeModeAndPage(hGridItem, ptCmd->wX, ptCmd->wY, ptCmd->bMode, FALSE, bArg);
		}
		ITEMSDataSetPage_13b(hGridItem, 255);
		INVENTORYSetCursorItem_jxd(hInventory, hGridItem);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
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
		ItemValidateWornItems(hUnit);
}

static void __fastcall ItemValidateWornItems(UNIT *hUnit)
{
	DWORD hInventory, hInv;
	DWORD hNode;
	UNIT *hItem;
	DWORD dwLoc, dwMode;
	BOOL fOk;

	if (hUnit->eType != UNIT_PLAYER)
		return;
	if (hUnit != UnitGetPlayer())
		return;
	hInventory = hUnit->ptInventory;
	while (1)
	{
		hNode = (DWORD)INVENTORYGetCategoryListHead_3rh(hInventory);
		if (!hNode)
			return;
		for (;;)
		{
			if (INVENTORYNodeGetCategory_26r(hNode) == 3)
			{
				hItem = (UNIT *)INVENTORYNodeGetKeyA_omb(hNode);
				dwLoc = UnitTestEquipSlotConflict_guw(hUnit, hItem);
				dwMode = hItem->dwMode;
				fOk = ITEMSTestFitsInventorySpace_cor(hItem, hUnit, 0, 0, 0);
				if (!ITEMSDataTestFlags_z4(hItem, 16384) && !ITEMSDataTestFlags_z4(hItem, 256))
				{
					if (!fOk)
						break;
				}
				else if (ITEMSDataTestFlags_z4(hItem, 16384) && fOk)
				{
					ITEMSDataSetFlags_grk(hItem, 16384, 0);
					hInv = hUnit->ptInventory;
					GfxPlayerRevive(hUnit);
					INVENTORYOfferRemoveDelta_nrf(hInv, hItem);
					GfxUnitSetTypeModesNotLoaded(hUnit, dwLoc);
					if (dwMode == 1 && !StatsTestModifying_2eq(hItem))
						ItemAddStatsToUnit(hItem, hUnit, 0, TRUE);
					INVENTORYOfferAddDelta_mbq(hInv, hItem);
					GfxUnitLoadSet(hUnit, 0);
				}
			}

			hNode = INVENTORYNodeGetNext_0t(hNode);
			if (!hNode)
				return;
		}
		ITEMSDataSetFlags_grk(hItem, 16384, 1);
		hInv = hUnit->ptInventory;
		GfxPlayerRevive(hUnit);
		INVENTORYOfferRemoveDelta_nrf(hInv, hItem);
		if (dwMode == 1)
			ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, TRUE);
		GfxUnitSetTypeModesNotLoaded(hUnit, dwLoc);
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

#line 2101
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hHandItem)
	{
		if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2113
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
	ITEMSSetCategory_0yb(hHandItem, ptCmd->bBodyLoc);
	hInventory = hOwner->ptInventory;
#line 2131
	D2ASSERT(hInventory);
	if (!INVENTORYAddItem_6wn(hInventory, hHandItem, 3))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!INVENTORYSetLocSlot_5k(hInventory, hHandItem, ptCmd->bBodyLoc))
	{
		wsprintfA(szText, "[INVENTORY ERROR] %s!\n", hHandItem ? "There's an item already on units body location" : "Trying to add a NULL item to body");
		ErrorManagerLog(szText);
		return;
	}
	GfxPlayerRevive(hOwner);
	INVENTORYOfferAddDelta_mbq(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
		GfxUnitLoadSet(hOwner, 0);
		if (hOwner == hPlayer)
		{
			bPlace = ptCmd->bBodyLoc;
			wClass = ITEMSGetWClassIndex_6i9(hHandItem);
			if (bPlace == 4)
				sgwRArmClass = wClass;
			else if (bPlace == 5)
				sgwLArmClass = wClass;
			if (!ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 8))
			{
				INVENTORYSetCursorItem_jxd(hInventory, 0);
				CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
			}
		}
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner);
		ItemValidateWornItems(hOwner);
		UISendMouseMove();
	}
	else
	{
#line 2171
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

#line 2188
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	bOpposite = ptCmd->bBodyLoc == 5 ? 4 : 5;
	hInventory = hOwner->ptInventory;
	hOpposite = (UNIT *)INVENTORYGetLocSlot_gb(hInventory, bOpposite);
#line 2202
	D2ASSERT(hOpposite);
	GfxPlayerRevive(hOwner);
	INVENTORYOfferRemoveDelta_nrf(hInventory, hOpposite);
	GfxUnitSetTypeModesNotLoaded(hOwner, UnitTestEquipSlotConflict_guw(hOwner, hOpposite));
	INVENTORYGetEquipField_y6y(hOwner, hInventory, &hOpposite, bOpposite);
	hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hOpposite);
#line 2209
	D2ASSERT(hRemove);
#line 2210
	D2ASSERT(hRemove == hOpposite);
	ItemRemoveStatsFromUnit(hRemove, hOwner, 0, 1);
	INVENTORYClearLocSlot_ft(hInventory, bOpposite);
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
		ITEMSSetCategory_0yb(hOpposite, 0);
		INVENTORYSetCursorItem_jxd(hInventory, hOpposite);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
	}
	if (hOpposite)
		ItemDestroyStatList(hOpposite);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hHandItem)
	{
		if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
		{
			UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
			hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2243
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
	ITEMSSetCategory_0yb(hHandItem, ptCmd->bBodyLoc);
	if (!INVENTORYAddItem_6wn(hInventory, hHandItem, 3))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!INVENTORYSetLocSlot_5k(hInventory, hHandItem, ptCmd->bBodyLoc))
	{
		wsprintfA(szText, "[INVENTORY ERROR] %s!\n", hHandItem ? "There's an item already on units body location" : "Trying to add a NULL item to body");
		ErrorManagerLog(szText);
		return;
	}
	GfxPlayerRevive(hOwner);
	INVENTORYOfferAddDelta_mbq(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hOwner, 0);
	if ((int)hOwner->eType >= UNIT_PLAYER && (int)hOwner->eType <= UNIT_MONSTER)
	{
		if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
			GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
		GfxUnitLoadSet(hOwner, 0);
		bPlace = ptCmd->bBodyLoc;
		wClass = ITEMSGetWClassIndex_6i9(hHandItem);
		if (bPlace == 4)
			sgwRArmClass = wClass;
		else if (bPlace == 5)
			sgwLArmClass = wClass;
		ItemAddStatsToUnit(hHandItem, hOwner, 0, FALSE);
		ItemRecountWornItems(hOwner);
		ItemValidateWornItems(hOwner);
		UISendMouseMove();
	}
	else
	{
#line 2285
		D2ASSERT(0);
	}
	if (hHandItem)
		ItemDestroyStatList(hHandItem);
}

static inline void ItemTakeOffBodyLoc(UNIT *hUnit, DWORD hInventory, UNIT **phItem, SCMD_ITEM *ptCmd)
{
	GfxPlayerRevive(hUnit);
	INVENTORYOfferRemoveDelta_nrf(hInventory, *phItem);
	GfxUnitSetTypeModesNotLoaded(hUnit, ptCmd->field_01);
	INVENTORYGetEquipField_y6y(hUnit, hInventory, phItem, ptCmd->bBodyLoc);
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

#line 2301
	D2ASSERT(ptCmd);
	hPlayer = UnitGetPlayer();
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2305
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 2307
	D2ASSERT(hInventory);
	hItem = (UNIT *)INVENTORYGetLocSlot_gb(hInventory, ptCmd->bBodyLoc);
	if (!hItem)
		return;
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hItem);
#line 2322
	D2ASSERT(hRemove);
#line 2323
	D2ASSERT(hRemove == hItem);
	INVENTORYClearLocSlot_ft(hInventory, ptCmd->bBodyLoc);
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
		if (!ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 32))
		{
			if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
			{
				UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
				hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2345
				D2ASSERT(hItem);
			}
			else
			{
				bPage = ptCmd->bPage;
				nMode = ptCmd->bMode;
				ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
			}
			ITEMSSetCategory_0yb(hItem, 0);
			INVENTORYSetCursorItem_jxd(hInventory, hItem);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
			ItemValidateWornItems(hUnit);
			fCursor = TRUE;
		}
	}
	else
	{
		hVerify = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2361
		D2ASSERT(hVerify == hRemove);
	}
	if (!fCursor)
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	else if (hItem)
		ItemDestroyStatList(hItem);
}

static inline void ItemCmdBodyLocToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hItem;
	UNIT *hRemove;
	DWORD hInventory;

	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2435
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hInventory = hUnit->ptInventory;
#line 2437
	D2ASSERT(hInventory);
	hItem = (UNIT *)INVENTORYGetLocSlot_gb(hInventory, ptCmd->bBodyLoc);
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hItem);
#line 2444
	D2ASSERT(hRemove);
#line 2445
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	INVENTORYClearLocSlot_ft(hInventory, ptCmd->bBodyLoc);
	if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2454
			D2ASSERT(hItem);
		}
	}
	else
		ItemChangeModeAndPage(hItem, 0, 0, ptCmd->bMode, FALSE, ptCmd->bPage);
	if (hUnit != UnitGetPlayer())
		return;
	UIInvClearDescAndSelection();
	ITEMSSetCategory_0yb(hItem, 0);
	INVENTORYSetCursorItem_jxd(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBodyLocCursor(SCMD_ITEM *ptCmd)
{
#line 2477
	D2ASSERT(ptCmd);
	if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 128))
	{
		ItemCmdBodyLocToCursor(ptCmd);
		return;
	}
	if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 64))
		ItemOnBodyLocCursorForPutOn(ptCmd);
}

static void __fastcall ItemChangeModeAndPage(UNIT *ptItem, WORD wX, WORD wY, int nMode, BOOL fRoom, BYTE bPage)
{
	DWORD hRoom;

#line 1330
	D2ASSERT(ptItem);
	hRoom = 0;
	if (fRoom && (wX || wY))
		hRoom = UnitFindRoom(wX, wY);
	ItemChangeMode(ptItem, hRoom, wX, wY, nMode, FALSE);
	ITEMSDataSetPage_13b(ptItem, bPage);
}

static void __fastcall ItemOnBodyLocCursorForPutOn(SCMD_ITEM *ptCmd)
{
	char szText[256];
	UNIT *hUnit;
	UNIT *hHandItem;
	DWORD hInventory;
	int nMode;
	WORD wClass;
	BYTE bPlace; 	BYTE bPage;

#line 2378
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2381
	D2ASSERT(UnitGetType(hUnit) == UNIT_PLAYER);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2388
		D2ASSERT(hHandItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	}
	ITEMSSetCategory_0yb(hHandItem, ptCmd->bBodyLoc);
	hInventory = hUnit->ptInventory;
#line 2395
	D2ASSERT(hInventory);
	if (!INVENTORYAddItem_6wn(hInventory, hHandItem, 3))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!INVENTORYSetLocSlot_5k(hInventory, hHandItem, ptCmd->bBodyLoc))
	{
		wsprintfA(szText, "[INVENTORY ERROR] %s!\n", "There's an item already on units body location");
		ErrorManagerLog(szText);
		return;
	}
	GfxPlayerRevive(hUnit);
	INVENTORYOfferAddDelta_mbq(hInventory, hHandItem);
	GfxUnitSetAllModesLoaded(hUnit, 0);
	ItemAddStatsToUnit(hHandItem, hUnit, 0, FALSE);
	ItemRecountWornItems(hUnit);
	ItemValidateWornItems(hUnit);
	bPlace = ptCmd->bBodyLoc;
	wClass = ITEMSGetWClassIndex_6i9(hHandItem);
	if (bPlace == 4)
		sgwRArmClass = wClass;
	else if (bPlace == 5)
		sgwLArmClass = wClass;
	GfxUnitLoadSet(hUnit, 0);
	UISendMouseMove();
	ItemDestroyStatList(hHandItem);
}

void __fastcall ItemOnStatEmptyCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hItem;
	UNIT *hUnit;
	UNIT *hCursor;
	DWORD hInventory;

#line 2491
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2494
	D2ASSERT(hItem);
	StatsUnitSetValue_wz(hItem, 70, ptCmd->dwQuantity);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 2499
	D2ASSERT(hUnit);
	hInventory = hUnit->ptInventory;
	if (!ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 8))
	{
		INVENTORYSetCursorItem_jxd(hInventory, 0);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
	}
	hCursor = (UNIT *)INVENTORYGetCursorItem_nkc(hInventory);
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

#line 2518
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
#line 2552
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
#line 2569
			ErrorManagerLog("got delete while no menu active at line %d of file %s\n", __LINE__,
				D2_THIS_FILE);
		}
		if (!INVENTORYRemoveItem_vge(hInventory, hItem))
		{
#line 2586
			ErrorManagerLog("NULL hRemove Error of item %x at line %d of file %s\n", hItem, __LINE__,
				D2_THIS_FILE);
			return;
		}
		BYTE bPage = ITEMSDataGetPage_7vn(hItem);
		if (bPage == 255)
		{
#line 2593
			ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
			return;
		}
		dwGrid = UnitGetInvRecordIndex_ki(hUnit, bPage);
		INVENTORYRemoveItemAt_2vn(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
		UISendMouseMove();
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		UINPCMenuOnNpcItemRemoved(ptCmd->dwItemId);
		return;
	}
	if (ptCmd->bPage == 255)
	{
#line 2607
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
	}
	else
	{
		if (!hItem)
		{
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, 0, &tItem, FALSE);
			ITEMSDataSetPage_13b(hItem, ptCmd->bPage);
		}
		else
		{
			dwOld = INVENTORYTestHasItem_ef(hInventory, hItem);
			if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
			{
				UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
				hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, 0, &tItem, FALSE);
				if (!hItem)
				{
#line 2627
					ErrorManagerLog("NULL Error %d at line %d of file %s\n", dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
				if (ptCmd->bPage != ITEMSDataGetPage_7vn(hItem))
				{
#line 2632
					ErrorManagerLog(" Add Error page conflict %d:%d  %dat line %d of file %s\n", ptCmd->bPage, ITEMSDataGetPage_7vn(hItem), dwOld, __LINE__, D2_THIS_FILE);
					return;
				}
			}
			else
			{
				BYTE bPage = ptCmd->bPage;
				ItemChangeModeAndPage(hItem, 0, 0, 0, FALSE, bPage);
			}
		}
		ITEMSDataSetPage_13b(hItem, ptCmd->bPage);

		if (!INVENTORYTestPlaceAt_0s(hInventory, hItem, ptCmd->wX, ptCmd->wY, UnitGetInvRecordIndex_ki(hUnit, ptCmd->bPage), &dwOut1, &dwOut2, ptCmd->bPage))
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
	bPage = ITEMSDataGetPage_7vn(hItem);
	hInventory = hOwner->ptInventory;
#line 2726
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hItem);
#line 2728
	D2ASSERT(hRemove);
#line 2729
	D2ASSERT(hRemove == hItem);

	dwGrid = UnitGetInvRecordIndex_ki(hOwner, bPage); INVENTORYRemoveItemAt_2vn(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, bPage);
	UIInvClearDescAndSelection();
	if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2744
		D2ASSERT(hItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	}
	INVENTORYSetCursorItem_jxd(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnGridCursor(SCMD_ITEM *ptCmd)
{
	DWORD dwMode;

#line 2762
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

#line 2668
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hHandItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 2678
		D2ASSERT(hHandItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hHandItem, 0, 0, nMode, FALSE, bPage);
	}
	hInventory = hOwner->ptInventory;
#line 2684
	D2ASSERT(hInventory);
	UnitSetX_ar(hHandItem, ptCmd->wX);
	UnitSetY_6n(hHandItem, ptCmd->wY);
	if (!INVENTORYAddItem_6wn(hInventory, hHandItem, 1))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	bPage = ITEMSDataGetPage_7vn(hHandItem);
	if (ptCmd->bPage == 255)
	{
#line 2701
		ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
		return;
	}

	if (!INVENTORYPlaceItemAt_6j(hInventory, hHandItem, UnitGetX_ypi(hHandItem), UnitGetY_a1(hHandItem), UnitGetInvRecordIndex_ki(hOwner, bPage), 1, bPage))
	{
#line 2705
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

#line 2777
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
	UnitSetX_ar(hItem, ptCmd->wX);
	UnitSetY_6n(hItem, ptCmd->wY);
	hInventory = hOwner->ptInventory;
#line 2798
	D2ASSERT(hInventory);
	if (INVENTORYAddItem_6wn(hInventory, hItem, 2))
	{
		INVENTORYPlaceBeltItem_0wm(hInventory, hItem, UnitGetX_ypi(hItem));
		INVENTORYSetCursorItem_jxd(hInventory, 0);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
		UIPanelSetBeltBoxHasItem(UnitGetX_ypi(hItem), 1);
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

#line 2831
	D2ASSERT(ptCmd);
	hOwner = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
	hBeltItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
	if (hOwner != UnitGetPlayer())
		return;
	hInventory = hOwner->ptInventory;
#line 2837
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hBeltItem);
	if (!hRemove)
		return;
#line 2845
	D2ASSERT(hRemove == hBeltItem);
	INVENTORYClearBeltSlot_byh(hInventory, ptCmd->wX);
	UIPanelResetBeltHover();
	UIPanelSetBeltBoxHasItem(ptCmd->wX, 0);
	if (!ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 32))
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hBeltItem, 0, 0, nMode, FALSE, bPage);
		INVENTORYSetCursorItem_jxd(hInventory, hBeltItem);
		CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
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
#line 2884
	D2ASSERT(hInventory);
	UnitSetX_ar(hItem, ptCmd->wX);
	UnitSetY_6n(hItem, ptCmd->wY);
	if (INVENTORYAddItem_6wn(hInventory, hItem, 2))
	{
		if (!INVENTORYPlaceBeltItem_0wm(hInventory, hItem, UnitGetX_ypi(hItem)))
		{
#line 2895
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
#line 2916
	D2ASSERT(hInventory);
	hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hItem);
#line 2918
	D2ASSERT(hRemove);
#line 2919
	D2ASSERT(hRemove == hItem);
	INVENTORYClearBeltSlot_byh(hInventory, ptCmd->wX);
	bPage = ptCmd->bPage;
	nMode = ptCmd->bMode;
	ItemChangeModeAndPage(hItem, 0, 0, nMode, FALSE, bPage);
	INVENTORYSetCursorItem_jxd(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
	ItemDestroyStatList(hItem);
}

void __fastcall ItemOnBeltCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hItem;

#line 2942
	D2ASSERT(ptCmd);
	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 2945
	D2ASSERT(hItem);
	if (hItem->dwMode == 2)
		ItemCmdBeltToCursor(ptCmd);
	else if (hItem->dwMode == 4)
		ItemCmdCursorToBelt(ptCmd);
}

DWORD __fastcall ItemGetSound(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(hItem->dwClassId);
#line 2960
	D2ASSERT(ptItemStats);
	if (!((WORD)ptItemStats->sound >= sgtItemData.sgawNumItemSounds[0])) {
		return sgtItemData.sgatItemSound[ptItemStats->sound].dwSound; }
	return 0;
}

DWORD __fastcall ItemGetSoundRemapped(UNIT *hItem)
{
	ITEMSTXT *ptItemStats;
	DWORD dwSound;

	ptItemStats = (ITEMSTXT *)ItemTblsGetItemStats_wb2(hItem->dwClassId);
#line 2974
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
	if (hItem && ptCmd->bGate == 1)
		StatsUnitSetValue_wz(hItem, ptCmd->bStat, ptCmd->dwValue);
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
#line 3177
		D2ASSERT(hItem);
		CursorSetBuySellItem(hItem, ptCmd->bSpellIcon);
		return;
	}
	if (ptCmd->bSpellIcon == 255)
	{
		hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
		if (hItem)
		{
			ITEMSDataSetFlags_grk(hItem, 4, 0);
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
#line 3197
	D2ASSERT(hItem);
	ITEMSDataSetFlags_grk(hItem, 4, 1);
	CursorSetBuySellItem(hItem, ptCmd->bSpellIcon);
}

void __fastcall ItemOnFlag(SCMD_39 *ptCmd)
{
	UNIT *hItem;

	hItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3210
	D2ASSERT(hItem);
	ITEMSDataSetFlags_grk(hItem, ptCmd->dwMask, ptCmd->dwSet);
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
#line 3220
	D2ASSERT(hUnit);
	dwGrid = UnitGetInvRecordIndex_ki(hUnit, 0);
	hInventory = hUnit->ptInventory;
	hItem = (UNIT *)INVENTORYGetLocSlot_gb(hInventory, ptCmd->bBodyLoc);
	ItemTakeOffBodyLoc(hUnit, hInventory, &hItem, ptCmd);
	hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hItem);
#line 3231
	D2ASSERT(hRemove);
#line 3232
	D2ASSERT(hRemove == hItem);
	ItemRemoveStatsFromUnit(hRemove, hUnit, 0, 1);
	ItemDestroyStatList(hRemove);
	INVENTORYClearLocSlot_ft(hInventory, ptCmd->bBodyLoc);
	GfxUnitLoadSet(hUnit, 0);
	if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		if (hUnit == UnitGetPlayer())
		{
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3244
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
	if (INVENTORYPlaceItemAt_6j(hInventory, hItem, ptCmd->wX, ptCmd->wY, dwGrid, 1, 0))
	{
		if (INVENTORYAddItem_6wn(hInventory, hItem, 1))
		{
			ITEMSSetCategory_0yb(hItem, 0);
			INVENTORYSetCursorItem_jxd(hInventory, 0);
			DWORD hCursorItem;
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
			ItemValidateWornItems(hUnit);
		}
		else
		{
			ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
			return;
		}
	}
	else
	{
#line 3269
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
#line 3285
	D2ASSERT(hUnit);
	if (hUnit != UnitGetPlayer())
		return;
	hInventory = hUnit->ptInventory;
	hCursor = (UNIT *)INVENTORYGetCursorItem_nkc(hInventory);
	if (!hCursor)
		return;
	dwId = hCursor->dwId;
	INVENTORYSetCursorItem_jxd(hInventory, 0);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
	UnitDestroyById(dwId, hCursor->eType);
	UINPCMenuOnCursorItemFreed(dwId);
}

void __fastcall ItemOnToCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hItem;
	DWORD hInventory;

	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 3305
	D2ASSERT(hUnit);
	if (UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM))
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
	hInventory = hUnit->ptInventory;
	INVENTORYSetCursorItem_jxd(hInventory, hItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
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
#line 3341
	D2ASSERT(hInventory);
	if (INVENTORYAddItem_6wn(hInventory, hItem, 1))
	{
		if (!ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 8))
		{
			hCtrlInventory = UnitGetPlayer()->ptInventory;
#line 3347
			D2ASSERT(hCtrlInventory);
			INVENTORYSetCursorItem_jxd(hCtrlInventory, 0);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hCtrlInventory));
		}
		ItemAddStatsToUnit(hItem, hUnit, 1, FALSE);
		StatsUnitRebuildExport_4vl(hUnit);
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
#line 3400
	D2ASSERT(hInventory);
	hGridItem = NULL;
	if (hOwner == hPlayer)
	{
		hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3404
		D2ASSERT(hGridItem);
		hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hGridItem);
#line 3406
		D2ASSERT(hRemove);
#line 3407
		D2ASSERT(hGridItem == hRemove);
		dwGrid = UnitGetInvRecordIndex_ki(hOwner, 0);
		INVENTORYRemoveItemAt_2vn(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, 0);
		UIInvClearDescAndSelection();
		UISendMouseMove();
	}
	if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1))
	{
		UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
		hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3418
		D2ASSERT(hGridItem);
	}
	else if (!hGridItem)
	{
		hGridItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3421
		D2ASSERT(hGridItem);
	}
	else
	{
		bPage = ptCmd->bPage;
		nMode = ptCmd->bMode;
		ItemChangeModeAndPage(hGridItem, 0, 0, nMode, FALSE, bPage);
	}
	ITEMSSetCategory_0yb(hGridItem, ptCmd->bBodyLoc);
	if (!INVENTORYAddItem_6wn(hInventory, hGridItem, 3))
	{
		ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
		return;
	}
	if (!INVENTORYSetLocSlot_5k(hInventory, hGridItem, ptCmd->bBodyLoc))
	{
		wsprintfA(szText, "[INVENTORY ERROR] %s!\n", "There's an item already on units body location");
		ErrorManagerLog(szText);
		return;
	}
	GfxPlayerRevive(hOwner);
	INVENTORYOfferAddDelta_mbq(hInventory, hGridItem);
	GfxUnitLoadSet(hOwner, 0);
	ItemAddStatsToUnit(hGridItem, hOwner, 0, FALSE);
	ItemRecountWornItems(hOwner);
	ItemValidateWornItems(hOwner);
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
#line 3488
	D2ASSERT(hInventory);
	hItem = NULL;
	if (hOwner->eType == UNIT_PLAYER)
	{
		if (ptCmd->bMode == 0 && hOwner == hPlayer)
		{
			hGridItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3496
			D2ASSERT(hGridItem);
			hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hGridItem);
#line 3498
			D2ASSERT(hRemove);
			dwGrid = UnitGetInvRecordIndex_ki(hOwner, ptCmd->bPage);
			INVENTORYRemoveItemAt_2vn(hInventory, ptCmd->wX, ptCmd->wY, dwGrid, 1, ptCmd->bPage);
			UIInvClearDescAndSelection();
			UnitDestroyById(hGridItem->dwId, hGridItem->eType);
			if (ptCmd->bPage == 255)
			{
#line 3512
				ErrorManagerLog(" Invalid page %d at line %d of file %s\n", 255, __LINE__, D2_THIS_FILE);
				return NULL;
			}
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
			ItemAddToInventoryGrid(ptCmd->wX, ptCmd->wY, ptCmd->bPage, hOwner, hItem);
			UISendMouseMove();
		}
		else if (ptCmd->bMode == 1)
		{
			hWorn = (UNIT *)INVENTORYGetLocSlot_gb(hInventory, ptCmd->bBodyLoc);
			if (!hWorn)
			{
				GfxPlayerRevive(hOwner);
				return NULL;
			}
			ItemTakeOffBodyLoc(hOwner, hInventory, &hWorn, ptCmd);
			hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hWorn);
#line 3542
			D2ASSERT(hRemove);
			ItemRemoveStatsFromUnit(hRemove, hOwner, 0, 1);
			INVENTORYClearLocSlot_ft(hInventory, ptCmd->bBodyLoc);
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
			ITEMSSetCategory_0yb(hItem, ptCmd->bBodyLoc);
			if (!INVENTORYAddItem_6wn(hInventory, hItem, 3))
			{
				ErrorManagerLog("[INVENTORY ERROR] Trying to add a NULL item!\n");
				return NULL;
			}
			if (!INVENTORYSetLocSlot_5k(hInventory, hItem, ptCmd->bBodyLoc))
			{
				wsprintfA(szText, "[INVENTORY ERROR] %s!\n", hItem ? "There's an item already on units body location" : "Trying to add a NULL item to body");
				ErrorManagerLog(szText);
				return NULL;
			}
			GfxPlayerRevive(hOwner);
			INVENTORYOfferAddDelta_mbq(hInventory, hItem);
			GfxUnitSetAllModesLoaded(hOwner, 0);
			if (ptCmd->field_01 == 0 || ptCmd->field_01 == 1)
				GfxUnitSetTypeModesNotLoaded(hOwner, ptCmd->field_01);
			GfxUnitLoadSet(hOwner, 0);
			if (hOwner == UnitGetPlayer())
			{
				bPlace = ptCmd->bBodyLoc;
				wClass = ITEMSGetWClassIndex_6i9(hItem);
				if (bPlace == 4)
					sgwRArmClass = wClass;
				else if (bPlace == 5)
					sgwLArmClass = wClass;
				if (!ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 8))
				{
					INVENTORYSetCursorItem_jxd(hInventory, 0);
					CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
				}
			}
			ItemAddStatsToUnit(hItem, hOwner, 0, FALSE);
			ItemRecountWornItems(hOwner);
			UISendMouseMove();
		}
		else if (ptCmd->bMode == ITEM_MODE_INVBELT && hOwner == hPlayer)
		{
			hBeltItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3596
			D2ASSERT(hBeltItem);
			hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hBeltItem);
#line 3598
			D2ASSERT(hRemove);
#line 3599
			D2ASSERT(hRemove == hBeltItem);
			INVENTORYClearBeltSlot_byh(hInventory, UnitGetX_ypi(hBeltItem));
			UIPanelResetBeltHover();
			UIPanelSetBeltBoxHasItem(UnitGetX_ypi(hBeltItem), 0);
			UnitDestroyById(hBeltItem->dwId, hBeltItem->eType);
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
#line 3612
			D2ASSERT(ptCmd->bMode == ITEM_MODE_INVBELT);
			UnitSetX_ar(hItem, ptCmd->wX);
#line 3614
			D2ASSERT(ptCmd->wX < 16);
			UnitSetY_6n(hItem, ptCmd->wY);
			if (INVENTORYAddItem_6wn(hInventory, hItem, 2))
			{
				if (!INVENTORYPlaceBeltItem_0wm(hInventory, hItem, UnitGetX_ypi(hItem)))
				{
#line 3618
					D2ASSERT(0);
				}
				INVENTORYSetCursorItem_jxd(hInventory, 0);
				CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
				UIPanelSetBeltBoxHasItem(UnitGetX_ypi(hItem), 1);
				UISendMouseMove();
				if (ITEMSMaskFlags_b7k7(ptCmd->dwFlags, 1024))
					GfxUnitAddOverlay(hItem, 70, 2, 0, 0, 0, 0, 0);
			}
			else
			{
#line 3630
				D2FATAL("[RECREATE ITEM BELT] Could not add to inventory!");
			}
		}
		else if (ptCmd->bMode == 4 && hOwner == hPlayer)
		{
			hHandItem = UnitGetFromId(ptCmd->dwItemId, UNIT_ITEM);
#line 3641
			D2ASSERT(hHandItem);
			UIPanelResetBeltHover();
			UnitDestroyById(hHandItem->dwId, hHandItem->eType);
			hItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, ptCmd->bMode, ptCmd, FALSE);
			UnitSetX_ar(hItem, ptCmd->wX);
			UnitSetY_6n(hItem, ptCmd->wY);
			INVENTORYSetCursorItem_jxd(hInventory, hItem);
			CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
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

#line 3678
	D2ASSERT(hItem);
	hList = StatsFindListByState_0j(hItem, 54);
	if (hList)
	{
		StatsUnitSetActiveStateBit_67(hItem, 54, 0);
		StatsUnitUnlinkList_ybq(hItem, hList);
		StatsListFree_1xn(hList);
		UnitUpdateAnimRate_jz(hItem);
	}
}

void __fastcall ItemCreateStatList(UNIT *hItem)
{
	DWORD hList;

	hList = StatsFindListByState_0j(hItem, 54);
	if (!hList)
	{
		hList = StatsAllocList_67n(0, 2, 25, hItem->eType, hItem->dwId);
		StatsSetListState_lxp(hList, 54);
		StatsSetListRemoveCallback_9o7(hList, ItemOnStatListCallback);
		StatsUnitLinkList_bw(hItem, hList);
		return;
	}
	StatsSetListState_lxp(hList, 54);
}

static void __fastcall ItemOnStatListCallback(DWORD dwUnit, DWORD dwState)
{
	StatsUnitSetActiveStateBit_67(dwUnit, dwState, 0);
}

BOOL __fastcall ItemTestStatListOrPlayerState(UNIT *hUnit)
{
	UNIT *hPlayer;

	if (StatsFindListByMask_t0r(hUnit, 2))
		return TRUE;
	hPlayer = UnitGetPlayer();
	if (hPlayer && StatsGetState_yq(hPlayer, 54))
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
#line 3741
	D2ASSERT(hUnit);
	dwLook = UnitTestEquipSlotConflict_guwRaw((DWORD)hUnit, (DWORD)hItem) & 255;
	dwMode = hItem->dwMode;
	if (ptCmd->dwAction == 256)
	{
		ITEMSDataSetFlags_grk(hItem, 256, ptCmd->dwFlagValue);
		hInventory = hUnit->ptInventory;
		GfxPlayerRevive(hUnit);
		INVENTORYOfferRemoveDelta_nrf(hInventory, hItem);
		if (dwMode == 1)
			ItemRemoveStatsFromUnit(hItem, hUnit, TRUE, TRUE);
		GfxUnitSetTypeModesNotLoaded(hUnit, dwLook);
	}
	else if (ptCmd->dwAction == 512)
	{
		ITEMSDataSetFlags_grk(hItem, 256, 0);
		hInventory = hUnit->ptInventory;
		GfxPlayerRevive(hUnit);
		INVENTORYOfferRemoveDelta_nrf(hInventory, hItem);
		GfxUnitSetTypeModesNotLoaded(hUnit, dwLook);
		if (dwMode == 1 && !StatsTestModifying_2eq(hItem))
			ItemAddStatsToUnit(hItem, hUnit, 0, TRUE);
		INVENTORYOfferAddDelta_mbq(hInventory, hItem);
	}
	else
		return;
	GfxUnitLoadSet(hUnit, 0);
	ItemValidateWornItems(hUnit);
}

void __fastcall ItemOnRemakeOnCursor(SCMD_ITEM *ptCmd)
{
	UNIT *hUnit;
	UNIT *hNewItem;
	DWORD hInventory;

#line 3765
	D2ASSERT(ptCmd);
	hUnit = UnitGetFromId(ptCmd->dwOwnerId, ptCmd->bOwnerType);
#line 3768
	D2ASSERT(hUnit);
	UnitDestroyById(ptCmd->dwItemId, UNIT_ITEM);
	hNewItem = ItemCreateFromMessage(ptCmd->dwItemId, ptCmd->wClass, 0, 0, 4, ptCmd, FALSE);
#line 3771
	D2ASSERT(hNewItem);
	StatsUnitSetValue_wz(hNewItem, 70, 1);
	hInventory = hUnit->ptInventory;
	INVENTORYSetCursorItem_jxd(hInventory, hNewItem);
	CursorSetHeldItem((UNIT *)INVENTORYGetCursorItem_nkc(hInventory));
}

int __fastcall ItemCalcWeaponAttackRate(UNIT *hItem)
{
	char szName[8];
	UNIT *hControl;
	DWORD dwWeaponClass;
	DWORD dwFirst;
	int nLength;
	int nSpeed;
	int nRate;

#line 3785
	D2ASSERT(UnitGetType (hItem) == UNIT_ITEM);
#line 3786
	D2ASSERT(ITEMSIsWeapon (hItem));
	nLength = 0;
	nSpeed = 0;
	dwFirst = 0;
	dwWeaponClass = ITEMSGetTypeWClass_6on(hItem);
	hControl = UnitGetControlUnit();
	COMPOSITGetCofName_763(hControl, hControl->dwClassId, 7, hControl->eType, hControl->ptInventory, szName, &dwWeaponClass, 0, 0);
	AnimTblsGetAnimInfo_3su(szName, &nLength, &nSpeed, &dwFirst);
#line 3807
	D2ASSERT(nLength);
	nRate = (int)StatsGetTotalValue_1vv(hItem, 92) + 100;
	nRate += (int)StatsGetTotalValue_1vv(hItem, 93);
	nRate += (int)StatsGetTotalValue_1vv(hItem, 94);
	nRate += StatsUnitGetValue_8t(hItem, 68);
	nSpeed = nRate * nSpeed / 100;
	return (nLength << 8) / nSpeed;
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
	for (hNode = (DWORD)INVENTORYGetCategoryListHead_3rh(hInventory); hNode; hNode = hNext)
	{
		hNext = INVENTORYNodeGetNext_0t(hNode);
		if (INVENTORYNodeGetCategory_26r(hNode) != 3)
			continue;
		hInvItem = (UNIT *)INVENTORYNodeGetKeyA_omb(hNode);
#line 3846
		D2ASSERT(hInvItem);
		GfxPlayerRevive(ptUnit);
		INVENTORYOfferRemoveDelta_nrf(hInventory, hInvItem);
		hRemove = (UNIT *)INVENTORYRemoveItem_vge(hInventory, hInvItem);
#line 3850
		D2ASSERT(hRemove);
#line 3851
		D2ASSERT(hRemove == hInvItem);
		DWORD dwSlot = INVENTORYFindSlotIndex_fe(hInventory, hInvItem);
		INVENTORYClearLocSlot_ft(hInventory, dwSlot);
		ItemRemoveStatsFromUnit(hRemove, ptUnit, 0, 1);
		ItemRecountWornItems(ptUnit);
	}
	INVENTORYSoftReset_zo(hInventory);
}

