#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\SaveLoad\\saveload.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "FogImports.h"
#include "../DATATBLS/DataTbls.h"

#define ITEMSAVE_TAG		19786
#define ITEMSAVE_PACKED		25
#define ITEMSAVE_BUFFER		64
#define ITEMSAVE_FLAG_NEW	1048576
#define ITEMSAVE_FLAG_COMPACT	2097152
#define ITEMSAVE_EAR_CODE	544366949


#pragma pack(push, 1)
struct ITEMSAVE
{
 	BYTE		bLocation;
 	BYTE		bNumItemsAttached;
 	int			nLevelId;
 	DWORD		nId;
 	BYTE		bMode;
 	BYTE		bSpecMods;
        DWORD           nValue;
 	DWORD		dwDurability;
 	DWORD		dwMaxDurability;
 	DWORD		dwX;
 	DWORD		dwY;
 	int			nModClass;
 	DWORD		dwFlags;
 	DWORD		dwInitSeed;
 	DWORD		dwItemSeed;
 	BYTE		bPage;
 	BYTE		bEarLevel;
 	char		szPlayerName[16];
 	WORD		wVersion;
 	DWORD		dwItemCode;
};
#pragma pack(pop)
typedef struct ITEMSAVE ITEMSAVE, *PTITEMSAVE;

struct BITBUFFER
{
 	BYTE		*pbData;
 	int			nLength;
 	int			nCurByte;
 	int			nCurBit;
};
typedef struct BITBUFFER BITBUFFER;


PTITEMSAVE __stdcall ItemSaveGet(PTITEMSAVE ptItemSave, HUNIT hItem)
{
	ITEMSAVE tItemSave;
	DWORD dwNode;
	DWORD dwInventory;
	int nQuantity;

	memset(&tItemSave, 0, sizeof(ITEMSAVE));
	tItemSave.bLocation = ITEMSGetCategory(hItem);
	if (ITEMSGetTypeHasInv(hItem))
	{
		dwInventory = hItem->ptInventory;
		dwNode = (DWORD)INVENTORYGetCategoryListHead((PTINVENTORY)dwInventory);
		if (dwNode)
		{
			do
			{
				tItemSave.bNumItemsAttached++;
				dwNode = (DWORD)INVENTORYNodeGetNext((PTINVLISTNODE)dwNode);
			} while (dwNode);
		}
	}
	tItemSave.wVersion = ITEMSDataGetVersion(hItem);
	tItemSave.dwItemCode = ITEMSGetTypeCode(hItem);
	tItemSave.nLevelId = (int)ITEMSGetLevelId(hItem);
	tItemSave.nId = hItem->dwClassId;
	tItemSave.bMode = (BYTE)hItem->dwMode;
	tItemSave.bSpecMods = (BYTE)ITEMSDataGetModType(hItem);
	if (ITEMSGetType(hItem) == 4)
		tItemSave.nValue = StatsUnitGetValue(hItem, 14);
	else
	{
		nQuantity = StatsUnitGetValue(hItem, 70);
#line 158
		D2ASSERT(nQuantity >= 0);
		tItemSave.nValue = nQuantity;
	}
	tItemSave.dwDurability = StatsUnitGetValue(hItem, 72);
	tItemSave.dwMaxDurability = StatsUnitGetBaseValue(hItem, 73);
	tItemSave.dwX = UnitGetX(hItem);
	tItemSave.dwY = UnitGetY(hItem);
	tItemSave.nModClass = (int)ITEMSDataGetUniqueOrSetRow(hItem);
	tItemSave.dwInitSeed = hItem->dwInitSeed;
	tItemSave.dwItemSeed = ITEMSGetItemSeedValue(hItem);
	tItemSave.dwFlags = ITEMSDataGetFlags(hItem);
	tItemSave.bPage = ITEMSDataGetPage(hItem);
	if (ITEMSGetType(hItem) == 7)
	{
		strcpy(tItemSave.szPlayerName, ITEMSGetNameBuffer(hItem));
		tItemSave.bEarLevel = ITEMSDataGetEarLevel(hItem);
	}
	*ptItemSave = tItemSave;
	return ptItemSave;
}

static int ItemSaveCountItems(PTINVENTORY hInventory)
{
	int nCount;
	DWORD dwNode;
	HUNIT hItem;

	nCount = 0;
	if (hInventory == NULL)
		return 0;
	hItem = (HUNIT)INVENTORYGetCursorItem(hInventory);
	if (hItem != NULL && !(hItem->dwFlags & 32768))
		nCount = 1;
	for (dwNode = (DWORD)INVENTORYGetCategoryListHead(hInventory); dwNode; dwNode = (DWORD)INVENTORYNodeGetNext((PTINVLISTNODE)dwNode))
	{
		hItem = INVENTORYNodeGetKeyA((PTINVLISTNODE)dwNode);
#line 292
		D2ASSERT(hItem);
		if (!(hItem->dwFlags & 32768))
			nCount++;
	}
	return nCount;
}

static int ItemSavePackItem(HUNIT hItem, BYTE *pbBuffer, int nSize)
{
	if (hItem->dwFlags & 32768)
		return 0;
	return ITEMSPackItem(hItem, pbBuffer, nSize, TRUE, TRUE, FALSE);
}

int __stdcall ItemSavePackList(PTINVENTORY hInventory, BYTE *pbBuffer, int nSize, DWORD dwUnused)
{
	BYTE *pbStart;
	int nCount;
	DWORD dwNode;
	HUNIT hItem;
	HUNIT hFirst;
	HUNIT hLeft;
	HUNIT hRight;
	BYTE bLocation;

	pbStart = pbBuffer;
	if (nSize < pbBuffer - pbStart + (int)sizeof(WORD))
		return pbBuffer - pbStart;
	*(WORD *)pbBuffer = ITEMSAVE_TAG;
	pbBuffer += sizeof(WORD);
	nCount = ItemSaveCountItems(hInventory);
	if (nSize < pbBuffer - pbStart + (int)sizeof(WORD))
		return pbBuffer - pbStart;
	*(WORD *)pbBuffer = (WORD)nCount;
	pbBuffer += sizeof(WORD);
	if (hInventory == NULL)
		return pbBuffer - pbStart;

	dwNode = (DWORD)INVENTORYGetCategoryListHead(hInventory);
	while (dwNode)
	{
		hItem = INVENTORYNodeGetKeyA((PTINVLISTNODE)dwNode);
		bLocation = ITEMSGetCategory(hItem);
		if (INVENTORYNodeGetCategory((PTINVLISTNODE)dwNode) == 3 && (bLocation == 4 || bLocation == 5))
		{
			dwNode = (DWORD)INVENTORYNodeGetNext((PTINVLISTNODE)dwNode);
			continue;
		}
		pbBuffer += ItemSavePackItem(hItem, pbBuffer, nSize - (pbBuffer - pbStart));
		dwNode = (DWORD)INVENTORYNodeGetNext((PTINVLISTNODE)dwNode);
	}

	hFirst = INVENTORYFindEquippedMatch(hInventory);
	hLeft = INVENTORYGetLocSlot(hInventory, 4);
	hRight = INVENTORYGetLocSlot(hInventory, 5);
	if (hFirst != NULL)
	{
		if (hLeft == hFirst)
		{
			pbBuffer += ItemSavePackItem(hLeft, pbBuffer, nSize - (pbBuffer - pbStart));
			if (hRight != NULL)
				pbBuffer += ItemSavePackItem(hRight, pbBuffer, nSize - (pbBuffer - pbStart));
		}
		else
		{
			pbBuffer += ItemSavePackItem(hRight, pbBuffer, nSize - (pbBuffer - pbStart));
			if (hLeft != NULL)
				pbBuffer += ItemSavePackItem(hLeft, pbBuffer, nSize - (pbBuffer - pbStart));
		}
	}
	else
	{
		if (hLeft != NULL)
			pbBuffer += ItemSavePackItem(hLeft, pbBuffer, nSize - (pbBuffer - pbStart));
		if (hRight != NULL)
			pbBuffer += ItemSavePackItem(hRight, pbBuffer, nSize - (pbBuffer - pbStart));
	}

	hItem = (HUNIT)INVENTORYGetCursorItem(hInventory);
	if (hItem != NULL)
		pbBuffer += ItemSavePackItem(hItem, pbBuffer, nSize - (pbBuffer - pbStart));
	return pbBuffer - pbStart;
}

int __stdcall ItemSaveUnpack(PTITEMSAVE ptItemSave, BYTE *pbBuffer)
{
	BITBUFFER tBuffer;
	DWORD i;
	int nOldId;
	PTITEMSTXT ptStats;
	BYTE bChar;

	memset(ptItemSave, 0, sizeof(ITEMSAVE));
	BitManipInitBuffer(&tBuffer, pbBuffer, ITEMSAVE_BUFFER);
	ptItemSave->dwFlags = BitManipReadUnsigned(&tBuffer, 32);
	if (ITEMSMaskFlags(ptItemSave->dwFlags, ITEMSAVE_FLAG_NEW))
	{
		if (ITEMSMaskFlags(ptItemSave->dwFlags, ITEMSAVE_FLAG_COMPACT))
		{
			ptItemSave->wVersion = (BYTE)BitManipReadUnsigned(&tBuffer, 10);
			ptItemSave->bLocation = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
			ptItemSave->nLevelId = 1;
			ptItemSave->bMode = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->dwX = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
			ptItemSave->dwY = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->bPage = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
			if (ITEMSMaskFlags(ptItemSave->dwFlags, 65536))
			{
				ptItemSave->dwItemCode = ITEMSAVE_EAR_CODE;
				ptItemSave->nModClass = BitManipReadUnsigned(&tBuffer, 3);
				ptItemSave->bEarLevel = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
				for (i = 0; i < 16; i++)
					ptItemSave->szPlayerName[i] = (BYTE)BitManipReadUnsigned(&tBuffer, 7);
			}
			else
				ptItemSave->dwItemCode = BitManipReadUnsigned(&tBuffer, 32);
		}
		else
		{
			ptItemSave->wVersion = (BYTE)BitManipReadUnsigned(&tBuffer, 10);
			ptItemSave->dwItemCode = BitManipReadUnsigned(&tBuffer, 32);
			ptItemSave->bLocation = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
			ptItemSave->bNumItemsAttached = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->nLevelId = (BYTE)BitManipReadUnsigned(&tBuffer, 12);
			ptItemSave->bMode = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->bSpecMods = (BYTE)BitManipReadUnsigned(&tBuffer, 4);
			ptItemSave->nValue = BitManipReadSigned(&tBuffer, 20);
			ptItemSave->dwDurability = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
			ptItemSave->dwMaxDurability = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
			ptItemSave->dwX = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
			ptItemSave->dwY = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
			ptItemSave->nModClass = BitManipReadSigned(&tBuffer, 10);
			ptItemSave->dwInitSeed = BitManipReadUnsigned(&tBuffer, 32);
			ptItemSave->dwItemSeed = BitManipReadUnsigned(&tBuffer, 32);
			ptItemSave->bPage = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
		}
		ptItemSave->nId = ItemTblsFindItemIndexByCode(ptItemSave->dwItemCode);
		return BitManipGetBytesUsed(&tBuffer);
	}
	ptItemSave->wVersion = 0;
	if (ITEMSMaskFlags(ptItemSave->dwFlags, 65536))
	{
		ptItemSave->bLocation = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
		ptItemSave->nLevelId = 1;
		BitManipReadSigned(&tBuffer, 10);
		ptItemSave->nId = ItemTblsFindItemIndexByCode(ITEMSAVE_EAR_CODE);
		ptItemSave->bMode = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
		ptItemSave->dwX = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
		ptItemSave->dwY = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
		ptItemSave->nModClass = BitManipReadSigned(&tBuffer, 10);
		ptItemSave->bPage = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
		ptItemSave->bEarLevel = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
		for (i = 0; i < 16; i++)
		{
			bChar = (BYTE)BitManipReadUnsigned(&tBuffer, 7);
			ptItemSave->szPlayerName[i] = bChar;
			if (!bChar)
				break;
		}
		ptItemSave->dwItemCode = ITEMSAVE_EAR_CODE;
		return ITEMSAVE_PACKED;
	}
	ptItemSave->bLocation = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
	ptItemSave->bNumItemsAttached = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
	ptItemSave->nLevelId = (BYTE)BitManipReadUnsigned(&tBuffer, 12);
	nOldId = BitManipReadSigned(&tBuffer, 10);
	ptItemSave->bMode = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
	ptItemSave->bSpecMods = (BYTE)BitManipReadUnsigned(&tBuffer, 4);
	ptItemSave->nValue = BitManipReadSigned(&tBuffer, 20);
	ptItemSave->dwDurability = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
	ptItemSave->dwMaxDurability = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
	ptItemSave->dwX = (BYTE)BitManipReadUnsigned(&tBuffer, 5);
	ptItemSave->dwY = (BYTE)BitManipReadUnsigned(&tBuffer, 3);
	ptItemSave->nModClass = BitManipReadSigned(&tBuffer, 10);
	ptItemSave->dwInitSeed = BitManipReadUnsigned(&tBuffer, 32);
	ptItemSave->dwItemSeed = BitManipReadUnsigned(&tBuffer, 32);
	ptItemSave->bPage = (BYTE)BitManipReadUnsigned(&tBuffer, 8);
	ptItemSave->nId = ItemTblsGetItemIndex(nOldId);
	ptStats = ItemTblsGetItemStats(ptItemSave->nId);
#line 516
	D2ASSERT(ptStats);
	ptItemSave->dwItemCode = ptStats->code;
	return ITEMSAVE_PACKED;
}
