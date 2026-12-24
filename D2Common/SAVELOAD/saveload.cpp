#define D2_THIS_FILE "C:\\D2\\Source\\D2Common\\SaveLoad\\saveload.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "FogImports.h"
#include "../DATATBLS/DataTbls.h"

#define ITEMSAVE_TAG		19786
#define ITEMSAVE_PACKED		25
#define ITEMSAVE_BUFFER		50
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

static int __fastcall ItemSavePackItem(HUNIT hItem, BYTE *pbBuffer, DWORD nSize);
static int __fastcall ItemSavePack(BYTE *pbBuffer, PTITEMSAVE ptItemSave, int nBytes);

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
#line 154
	if (ITEMSGetTypeDebug(hItem, D2_THIS_FILE, __LINE__) == 4)
		tItemSave.nValue = StatsUnitGetValue(hItem, 14);
	else
	{
		nQuantity = StatsUnitGetValue(hItem, 70);
#line 165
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
#line 179
	if (ITEMSGetTypeDebug(hItem, D2_THIS_FILE, __LINE__) == 7)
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
#line 299
		D2ASSERT(hItem);
		if (!(hItem->dwFlags & 32768))
			nCount++;
	}
	return nCount;
}

int __stdcall ItemSavePackList(PTINVENTORY hInventory, BYTE *pbBuffer, DWORD nSize, DWORD dwUnused)
{
	int nCount;
	int nTotal;
	int nWritten;
	DWORD dwNode;
	HUNIT hItem;
	HUNIT hFirst;
	HUNIT hLeft;
	HUNIT hRight;
	BYTE bLocation;

	*(WORD *)pbBuffer = ITEMSAVE_TAG;

	pbBuffer += sizeof(WORD);
	nSize -= sizeof(WORD);
	nCount = ItemSaveCountItems(hInventory);

	*(WORD *)pbBuffer = (WORD)nCount;
	pbBuffer += sizeof(WORD);
	nSize -= sizeof(WORD);
	nTotal = 2 * sizeof(WORD);
	if (hInventory == NULL)
		return nTotal;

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
		nWritten = ItemSavePackItem(hItem, pbBuffer, nSize);
		pbBuffer += nWritten;
		nTotal += nWritten;
		nSize -= nWritten;
		dwNode = (DWORD)INVENTORYNodeGetNext((PTINVLISTNODE)dwNode);
	}

	hFirst = INVENTORYFindEquippedMatch(hInventory);
	hLeft = INVENTORYGetLocSlot(hInventory, 4);
	hRight = INVENTORYGetLocSlot(hInventory, 5);
	if (hFirst != NULL)
	{
		if (hLeft == hFirst)
		{
			nWritten = ItemSavePackItem(hLeft, pbBuffer, nSize);
			pbBuffer += nWritten;
			nTotal += nWritten;
			nSize -= nWritten;
			if (hRight != NULL)
			{
				nWritten = ItemSavePackItem(hRight, pbBuffer, nSize);
				pbBuffer += nWritten;
				nTotal += nWritten;
				nSize -= nWritten;
			}
		}
		else if (hRight == hFirst)
		{
			nWritten = ItemSavePackItem(hRight, pbBuffer, nSize);
			pbBuffer += nWritten;
			nTotal += nWritten;
			nSize -= nWritten;
			if (hLeft != NULL)
			{
				nWritten = ItemSavePackItem(hLeft, pbBuffer, nSize);
				pbBuffer += nWritten;
				nTotal += nWritten;
				nSize -= nWritten;
			}
		}
	}
	else
	{
		if (hLeft != NULL)
		{
			nWritten = ItemSavePackItem(hLeft, pbBuffer, nSize);
			pbBuffer += nWritten;
			nTotal += nWritten;
			nSize -= nWritten;
		}
		if (hRight != NULL)
		{
			nWritten = ItemSavePackItem(hRight, pbBuffer, nSize);
			pbBuffer += nWritten;
			nTotal += nWritten;
			nSize -= nWritten;
		}
	}

	hItem = (HUNIT)INVENTORYGetCursorItem(hInventory);
	if (hItem != NULL)
		nTotal += ItemSavePackItem(hItem, pbBuffer, nSize);
	return nTotal;
}

static int __fastcall ItemSavePackItem(HUNIT hItem, BYTE *pbBuffer, DWORD nSize)
{
	ITEMSAVE tNodeResult;
	ITEMSAVE tPacked;
	ITEMSAVE tResult;
	DWORD dwInventory;
	DWORD dwNode;
	int nTotal;
	int nBytes;

	if (hItem->dwFlags & 32768)
		return 0;
	if (nSize < sizeof(ITEMSAVE))
	{
#line 217
		D2FATAL("Out of memory in save buffer.\n");
	}
	{
		ITEMSAVE tItemSave;

		tItemSave = *ItemSaveGet(&tResult, hItem);
		*(WORD *)pbBuffer = ITEMSAVE_TAG;
		pbBuffer += sizeof(WORD);
		tPacked = tItemSave;
	}
	nBytes = ItemSavePack(pbBuffer, &tPacked, ITEMSAVE_BUFFER);
	pbBuffer += nBytes;
	nTotal = sizeof(WORD) + nBytes;
	nSize -= sizeof(WORD) + nBytes;
	if (tPacked.bNumItemsAttached > 0)
	{
		dwInventory = hItem->ptInventory;
		for (dwNode = (DWORD)INVENTORYGetCategoryListHead((PTINVENTORY)dwInventory); dwNode; dwNode = (DWORD)INVENTORYNodeGetNext((PTINVLISTNODE)dwNode))
		{
			ITEMSAVE tNodeSave;

			if (nSize < sizeof(ITEMSAVE))
			{
#line 246
				D2FATAL("Out of memory in save buffer.\n");
			}
			tNodeSave = *ItemSaveGet(&tNodeResult, INVENTORYNodeGetKeyA((PTINVLISTNODE)dwNode));
			tResult = tNodeSave;
			*(WORD *)pbBuffer = ITEMSAVE_TAG;
			pbBuffer += sizeof(WORD);
			nBytes = ItemSavePack(pbBuffer, &tResult, ITEMSAVE_BUFFER);
			pbBuffer += nBytes;
			nTotal += sizeof(WORD) + nBytes;
			nSize -= sizeof(WORD) + nBytes;
		}
	}
	return nTotal;
}

static int __fastcall ItemSavePack(BYTE *pbBuffer, PTITEMSAVE ptItemSave, int nBytes)
{
	BITBUFFER tBuffer;
	PTITEMSTXT ptItemStats;
	int i;

	BitManipInitBuffer(&tBuffer, pbBuffer, ITEMSAVE_BUFFER);
	ptItemStats = ItemTblsGetItemStats(ptItemSave->nId);
	if (ptItemStats->compactsave)
		ITEMSSetOrClearFlags(&ptItemSave->dwFlags, ITEMSAVE_FLAG_COMPACT, TRUE);
	ptItemSave->dwFlags |= ITEMSAVE_FLAG_NEW;
	BitManipWrite(&tBuffer, ptItemSave->dwFlags, 32);
	if (ITEMSMaskFlags(ptItemSave->dwFlags, ITEMSAVE_FLAG_COMPACT))
	{
		BitManipWrite(&tBuffer, ptItemSave->wVersion, 10);
#line 58
		D2ASSERT(ptItemSave->wVersion < 1024);
		BitManipWrite(&tBuffer, ptItemSave->bLocation, 5);
#line 60
		D2ASSERT(ptItemSave->bLocation < 32);
		BitManipWrite(&tBuffer, ptItemSave->bMode, 3);
#line 62
		D2ASSERT(ptItemSave->bMode < 8);
		if (ptItemSave->dwX >= 32)
			ptItemSave->dwX = 0;
		BitManipWrite(&tBuffer, ptItemSave->dwX, 5);
		if (ptItemSave->dwY >= 8)
			ptItemSave->dwX = 0;
		BitManipWrite(&tBuffer, ptItemSave->dwY, 3);
#line 70
		D2ASSERT((int)ptItemSave->nModClass < 512 && (int)ptItemSave->nModClass >= -512);
		BitManipWrite(&tBuffer, ptItemSave->bPage, 8);
		if (ITEMSMaskFlags(ptItemSave->dwFlags, 65536))
		{
			BitManipWrite(&tBuffer, ptItemSave->nModClass, 3);
			BitManipWrite(&tBuffer, ptItemSave->bEarLevel, 8);
			for (i = 0; i < sizeof(ptItemSave->szPlayerName); i++)
			{
#line 80
				D2ASSERT((int)ptItemSave->szPlayerName[i] < 128 && (int)ptItemSave->szPlayerName[i] >= -128);
				BitManipWrite(&tBuffer, ptItemSave->szPlayerName[i], 7);
			}
		}
		else
			BitManipWrite(&tBuffer, ptItemSave->dwItemCode, 32);
	}
	else
	{
		BitManipWrite(&tBuffer, ptItemSave->wVersion, 10);
#line 93
		D2ASSERT(ptItemSave->wVersion < 1024);
#line 95
		D2ASSERT(ptItemSave->dwItemCode);
		BitManipWrite(&tBuffer, ptItemSave->dwItemCode, 32);
		BitManipWrite(&tBuffer, ptItemSave->bLocation, 5);
#line 100
		D2ASSERT(ptItemSave->bLocation < 32);
		BitManipWrite(&tBuffer, ptItemSave->bNumItemsAttached, 3);
#line 102
		D2ASSERT(ptItemSave->bNumItemsAttached < 8);
		BitManipWrite(&tBuffer, ptItemSave->nLevelId, 12);
#line 104
		D2ASSERT(ptItemSave->nLevelId < 4096);
		BitManipWrite(&tBuffer, ptItemSave->bMode, 3);
#line 106
		D2ASSERT(ptItemSave->bMode < 8);
		BitManipWrite(&tBuffer, ptItemSave->bSpecMods, 4);
#line 108
		D2ASSERT(ptItemSave->bSpecMods < 16);
		BitManipWrite(&tBuffer, ptItemSave->nValue, 20);
#line 110
		D2ASSERT(ptItemSave->nValue < (1<<20));
		BitManipWrite(&tBuffer, ptItemSave->dwDurability, 8);
		BitManipWrite(&tBuffer, ptItemSave->dwMaxDurability, 8);
		if (ptItemSave->dwX >= 32)
			ptItemSave->dwX = 0;
		BitManipWrite(&tBuffer, ptItemSave->dwX, 5);
		if (ptItemSave->dwY >= 8)
			ptItemSave->dwY = 0;
		BitManipWrite(&tBuffer, ptItemSave->dwY, 3);
		BitManipWrite(&tBuffer, ptItemSave->nModClass, 10);
#line 121
		D2ASSERT((int)ptItemSave->nModClass < 512 && (int)ptItemSave->nModClass >= -512);
		BitManipWrite(&tBuffer, ptItemSave->dwInitSeed, 32);
		BitManipWrite(&tBuffer, ptItemSave->dwItemSeed, 32);
		BitManipWrite(&tBuffer, ptItemSave->bPage, 8);
	}
	return BitManipGetBytesUsed(&tBuffer);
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
		if (ptItemSave->nId == -1)
			return 0;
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
	if (ptStats == NULL)
		return 0;
	ptItemSave->dwItemCode = ptStats->code;
	return ITEMSAVE_PACKED;
}
