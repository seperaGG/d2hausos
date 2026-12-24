#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Engine\\GfxUtil.cpp"
#include "D2Client.h"
#include "DataTbls.h"
#include "D2Macros.h"

DWORD sgadwGfxUnitTypes[3] = { 0, 1, 2 };
DWORD sgdwGfxUnitTypes = 3;
DWORD sgadwGfxPlrComponents[7] = { 0, 1, 2, 3, 4, 8, 9 };
DWORD sgdwGfxPlrComponents = 7;
DWORD sgadwGfxMonModeCodes[16] = {0};
DWORD sgadwGfxCompCodes[16] = {0};
DWORD sgadwGfxObjModeCodes[8] = {0};
DWORD sgadwGfxArmorCodes[3] = {0};
DWORD sgadwGfxPlrModeCodes[20] = {0};
DWORD sgdw1017cda0 = 0;

#define GFXTOKEN_LIT	544500076u
#define GFXTOKEN_XXX	544766072u
#define GFXTOKEN_HSH	543716200u
#define GFXTOKEN_XBW	544694904u
#define GFXTOKEN_BOW	544698210u
extern const DWORD scdwGfxTokenLit = GFXTOKEN_LIT;
typedef struct GFXUTILNODE GFXUTILNODE;
struct GFXUTILNODE
{
 	DWORD		field_00;
 	DWORD		field_04;
 	DWORD		field_08;
 	GFXUTILNODE	*ptNext;
};

DWORD __fastcall GfxUtil100d25b0(UNIT *ptUnit);
DWORD __fastcall GFXUTILUnitGetMode(UNIT *ptUnit);
DWORD __fastcall GFXUTILUnitGetClass(UNIT *ptUnit);
DWORD __fastcall GFXUTILUnitGetDrawInventory(UNIT *ptUnit);
static BOOL __fastcall sGetCelContextInfo(UNIT *ptUnit, D2CELCONTEXT *ptCelContext, DWORD *pdwArg3, DWORD dwMode);
DWORD __fastcall GFXUTILCofTestLayerSelect(BYTE *lpbCofData, int eComponent);
static DWORD __fastcall GFXUTILOverlayGetDirections(DWORD eOverlay);
#define GFXUTILUnitGetType(hUnit)	GfxUtil100d25b0(hUnit)

void __fastcall GFXUTILInitTokenCodes(void)
{
	TOKENTXT *ptToken;
	DWORD i;

	for (i = 0; i < 16; i++)
		sgadwGfxCompCodes[i] = 0;
	for (i = 0; i < 16; i++)
	{
		ptToken = (TOKENTXT *)TokTblsGetComponent(i);
#line 61
		D2ASSERT(ptToken);
		sgadwGfxCompCodes[i] = ptToken->token;
	}
	for (i = 0; i < 20; i++)
		sgadwGfxPlrModeCodes[i] = 0;
	for (i = 0; i < 20; i++)
	{
		ptToken = (TOKENTXT *)TokTblsGetPlayerToken(i, 1);
#line 70
		D2ASSERT(ptToken);
		sgadwGfxPlrModeCodes[i] = ptToken->token;
	}
	for (i = 0; i < 16; i++)
		sgadwGfxMonModeCodes[i] = 0;
	for (i = 0; i < 16; i++)
	{
		ptToken = (TOKENTXT *)TokTblsGetMonsterToken(i, 1);
#line 79
		D2ASSERT(ptToken);
		sgadwGfxMonModeCodes[i] = ptToken->token;
	}
	for (i = 0; i < 8; i++)
		sgadwGfxObjModeCodes[i] = 0;
	for (i = 0; i < 8; i++)
	{
		ptToken = (TOKENTXT *)TokTblsGetObjectToken(i, 1);
#line 88
		D2ASSERT(ptToken);
		sgadwGfxObjModeCodes[i] = ptToken->token;
	}
	for (i = 0; i < 3; i++)
		sgadwGfxArmorCodes[i] = 0;
	for (i = 0; i < 3; i++)
	{
		ptToken = (TOKENTXT *)TokTblsGetArmor(i);
#line 97
		D2ASSERT(ptToken);
		sgadwGfxArmorCodes[i] = ptToken->token;
	}
}

DWORD __fastcall GfxUtil100d25b0(UNIT *ptUnit)
{
	DWORD eType = ptUnit->eType;
	DWORD dwClass = ptUnit->dwClassId;
	DWORD dwMode = UnitGetAnimMode(ptUnit);

	SkillsClearFlagIfMatched(ptUnit, &eType, &dwClass, &dwMode);
	return eType;
}

DWORD __fastcall GFXUTILUnitGetMode(UNIT *ptUnit)
{
	DWORD eType = ptUnit->eType;
	DWORD dwClass = ptUnit->dwClassId;
	DWORD dwMode = UnitGetAnimMode(ptUnit);

	SkillsClearFlagIfMatched(ptUnit, &eType, &dwClass, &dwMode);
	return dwMode;
}

DWORD __fastcall GFXUTILUnitGetClass(UNIT *ptUnit)
{
	DWORD eType = ptUnit->eType;
	DWORD dwClass = ptUnit->dwClassId;
	DWORD dwMode = UnitGetAnimMode(ptUnit);

	SkillsClearFlagIfMatched(ptUnit, &eType, &dwClass, &dwMode);
	return dwClass;
}

DWORD __fastcall GFXUTILUnitGetDrawInventory(UNIT *ptUnit)
{
	UNIT *ptOwner;

	if (StatsGetState(ptUnit, 63))
	{
		ptOwner = UnitFindReferenced(ptUnit);
		if (ptOwner)
			return ptOwner->ptInventory;
	}
	return ptUnit->ptInventory;
}

void __fastcall GFXUTILAddNode(GFXUTILNODE **pptHead, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4, DWORD *pdwCount, DWORD *pdwBytes)
{
	GFXUTILNODE *ptNode;

#line 178
	ptNode = (GFXUTILNODE *)D2ALLOC2(sizeof(GFXUTILNODE));
#line 179
	D2ASSERT(ptNode);
	*pdwBytes += sizeof(GFXUTILNODE);
	memset(ptNode, 0, sizeof(GFXUTILNODE));

	ptNode->field_00 = dwArg2;
	ptNode->field_04 = dwArg3;
	ptNode->field_08 = dwArg4;
	ptNode->ptNext = *pptHead;
	*pptHead = ptNode;
	(*pdwCount)++;
}

GFXUTILNODE *__fastcall GFXUTILFindNode(GFXUTILNODE *ptHead, DWORD dwArg2, DWORD dwArg3)
{
	GFXUTILNODE *ptNode;

	for (ptNode = ptHead; ptNode; ptNode = ptNode->ptNext)
		if (ptNode->field_08 == dwArg3 && ptNode->field_04 == dwArg2)
			return ptNode;
	return NULL;
}

void __fastcall GFXUTILFreeNodes(GFXUTILNODE **pptHead, DWORD *pdwBytes)
{
	GFXUTILNODE *ptNode, *ptNext;

	ptNode = *pptHead;
	while (ptNode)
	{
		ptNext = ptNode->ptNext;
#line 218
		D2FREE2(ptNode);
		*pdwBytes -= sizeof(GFXUTILNODE);
		ptNode = ptNext;
	}
	*pptHead = NULL;
}

DWORD __fastcall GFXUTILUnitGetToken(UNIT *ptUnit)
{
	TOKENTXT *ptToken;
	DWORD dwClass = GFXUTILUnitGetClass(ptUnit);

	switch (GFXUTILUnitGetType(ptUnit))
	{
	case UNIT_PLAYER:
		ptToken = (TOKENTXT *)TokTblsGetPlayerToken(dwClass, 0);
#line 237
		D2ASSERT(ptToken);
		break;
	case UNIT_MONSTER:
		ptToken = (TOKENTXT *)TokTblsGetMonsterToken(dwClass, 0);
#line 241
		D2ASSERT(ptToken);
		break;
	case UNIT_OBJECT:
		ptToken = (TOKENTXT *)TokTblsGetObjectToken(dwClass, 0);
#line 245
		D2ASSERT(ptToken);
		break;
	default:
		return 0;
	}
	return ptToken->token;
}

void __fastcall GFXUTILItemGetPictureMode(UNIT *ptUnit, DWORD *pdwMode)
{
	switch (GFXUTILUnitGetMode(ptUnit))
	{
	case 0:
	case 1:
	case 2:
	case 4:
	case 6:
		*pdwMode = 4;
		return;
	case 3:
	case 5:
		*pdwMode = 3;
		return;
	default:
#line 274
		D2ASSERT(0);
	}
}

void __fastcall GFXUTILUnitGetTorsoArmor(UNIT *ptUnit, BOOL fNoArmor, BYTE *pbArmor)
{
	UNIT *ptItem;
	ITEMSTXT *ptStats;
	const BYTE *pbFrom;
	int i;

	ptItem = (UNIT *)INVENTORYGetLocSlot(GFXUTILUnitGetDrawInventory(ptUnit), 3);
	if (!fNoArmor && D2CommonITEMSTestEffectsActive(ptItem))
	{
		ptStats = (ITEMSTXT *)ItemTblsGetItemStats(GFXUTILUnitGetClass(ptItem));
#line 295
		D2ASSERT(ptStats);
		pbFrom = &ptStats->rArm;
		for (i = 0; i < 6; i++)
			pbArmor[i] = pbFrom[i];
		return;
	}
	for (i = 0; i < 6; i++)
		pbArmor[i] = 0;
}

void __fastcall GFXUTILUnitGetCelSize(UNIT *ptUnit, DWORD dwDirection, DWORD dwFrame, DWORD *pdwWidth, DWORD *pdwHeight)
{
	D2CELCONTEXT tCelContext;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.hCelFile = NULL;
	tCelContext.dwDirection = dwDirection;
	tCelContext.dwFrame = dwFrame;
	tCelContext.bComponent = 1;
	if (sGetCelContextInfo(ptUnit, &tCelContext, &dwFrame, (DWORD)-1) && D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
	{
#line 336
		D2ASSERT(tCelContext.hCel);
		*pdwWidth = D2CMPCelGetWidth(tCelContext.hCel);
		*pdwHeight = D2CMPCelGetHeight(tCelContext.hCel);
	}
}

BOOL __fastcall GFXUTILUnitTestCelOnScreen(UNIT *ptUnit, int nX, int nY)
{
	D2CELCONTEXT tCelContext;
	DWORD dwFrame, dwFrame2;
	DWORD dwOut;
	int nScreenX, nScreenY;

	nScreenX = nX - ScrollGetOffsetX();
	nScreenY = nY - ScrollGetOffsetY();
	if (GfxUnitTestOnScreen(ptUnit, nScreenX, nScreenY, 0, FALSE))
	{
		UnitGetAnimFrameAndCount(ptUnit, &dwFrame, &dwFrame2);
		memset(&tCelContext, 0, sizeof(tCelContext));
		if (GFXUTILUnitGetCelContext(&tCelContext, ptUnit, 0, UnitGetPathFlagByte(ptUnit), dwFrame, &dwOut, 1, (DWORD)-1) && D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1) && tCelContext.hCel)
			return GFXUTILCelTestOnScreen(tCelContext.hCel, nScreenX, nScreenY, FALSE);
	}
	return FALSE;
}

BOOL __fastcall GFXUTILCelTestOnScreen(D2CEL *hCel, int nX, int nY, BOOL fWiden)
{
	int nHeight, nBottom, nLeft, nWidth;

	nHeight = (int)D2CMPCelGetHeight(hCel);
	nBottom = D2CMPCelGetOffsetY(hCel) + nY;
	nLeft = D2CMPCelGetOffsetX(hCel) + nX;
	nWidth = (int)D2CMPCelGetWidth(hCel);
	if (fWiden)
	{
		nLeft -= nHeight;
		nWidth += nHeight;
	}
	if (nLeft > gnScreenWidth)
		return FALSE;
	if (nWidth + nLeft < 0)
		return FALSE;
	if (nBottom - nHeight > gnScreenHeight)
		return FALSE;
	return nBottom + nHeight >= 0;
}

BOOL __fastcall GFXUTILDoesUnitUseComponent(UNIT *ptUnit, int eComponent)
{
	DWORD dwType, dwClass, i;
	BYTE *lpbStartByte;

#line 550
	D2ASSERT(eComponent < NUM_COMPONENTS);
	dwType = GFXUTILUnitGetType(ptUnit);
	dwClass = GFXUTILUnitGetClass(ptUnit);
	switch (dwType)
	{
	case UNIT_PLAYER:
		for (i = 0; i < sgdwGfxPlrComponents; i++)
			if (sgadwGfxPlrComponents[i] == (DWORD)eComponent)
				return TRUE;
		break;
	case UNIT_MONSTER:
	{
		MONSTATS *ptStats = (MONSTATS *)MonsterTblsGetStats(dwClass);

#line 571
		D2ASSERT(ptStats);
		lpbStartByte = &ptStats->HD;
#line 573
		D2ASSERT((lpbStartByte + eComponent));
		if (*(lpbStartByte + eComponent) == 1)
			return TRUE;
		break;
	}
	case UNIT_OBJECT:
	{
		OBJECTSTXT *ptStats = (OBJECTSTXT *)ObjTblsGetObject(dwClass);

#line 583
		D2ASSERT(ptStats);
		lpbStartByte = &ptStats->HD;
#line 585
		D2ASSERT((lpbStartByte + eComponent));
		if (*(lpbStartByte + eComponent) == 1)
			return TRUE;
		break;
	}
	case UNIT_ITEM:
		if (eComponent == 1)
			return TRUE;
		break;
	default:
#line 602
		D2FATAL("[GFXUTILDoesUnitUseComponent] This should never happen.\n");
	}
	return FALSE;
}

static inline BOOL sGetItemContextFileName(UNIT *ptUnit, D2CELCONTEXT *ptCelContext)
{
	ITEMSTXT *ptStats;
	BYTE bGfxIndex;

	ptStats = (ITEMSTXT *)ItemTblsGetItemStats(GFXUTILUnitGetClass(ptUnit));
#line 425
	D2ASSERT(ptStats);
	if (ptCelContext->dwMode == 4)
	{
		bGfxIndex = ITEMSDataGetGfxIndex(ptUnit);
		if (ptStats->uniqueinvfile[0] && D2CommonITEMSDataGetModType(ptUnit) == 7)
		{
			ptCelContext->tUnitInfo.pszFileName = ptStats->uniqueinvfile;
			ptCelContext->bUnitFlags |= 1;
			return TRUE;
		}
		if (ptStats->setinvfile[0] && D2CommonITEMSDataGetModType(ptUnit) == 5)
		{
			ptCelContext->tUnitInfo.pszFileName = ptStats->setinvfile;
			ptCelContext->bUnitFlags |= 16;
			return TRUE;
		}
		if (ITEMSGetVarInvGfx(ptUnit))
		{
			ptCelContext->tUnitInfo.pszFileName = ITEMSGetVarInvGfxFile(ptUnit, bGfxIndex);
			return TRUE;
		}
		ptCelContext->tUnitInfo.pszFileName = ptStats->invfile;
		return TRUE;
	}
	if (ptCelContext->dwMode == 3)
	{
		ptCelContext->tUnitInfo.pszFileName = ptStats->flippyfile;
		return TRUE;
	}
#line 463
	D2FATAL("[sGetItemContextFileName] This should never happen.\n");
}

static inline BOOL GfxUtilOverlayContext(D2CELCONTEXT *ptCelContext)
{
	OVERLAYTXT *ptStats;

	ptCelContext->bUnitFlags |= 2;
	ptStats = (OVERLAYTXT *)OverlayTblsGetOverlay(ptCelContext->dwOverlayClass);
#line 473
	D2ASSERT(ptStats);
	ptCelContext->tUnitInfo.pszFileName = ptStats->Filename;
	return TRUE;
}

static inline DWORD GfxUtilWeaponToken(UNIT *ptUnit, int eComponent)
{
	DWORD dwInv, dwIndex, dwKey;
	UNIT *ptItem;
	ITEMSTXT *ptStats;

#line 493
	D2ASSERT(eComponent < NUM_COMPONENTS);
	dwInv = GFXUTILUnitGetDrawInventory(ptUnit);
	dwKey = COMPOSITGetUnitWeaponClassRaw((DWORD)ptUnit, dwInv, (DWORD)&dwIndex, (DWORD)-1, 1);
	if (dwKey == GFXTOKEN_XBW)
	{
		if (eComponent == 5 || eComponent == 6)
		{
			ptItem = (UNIT *)INVENTORYGetBodyLocItem(dwInv, 5);
			if (ptItem)
			{
				ptStats = (ITEMSTXT *)ItemTblsGetItemStats(GFXUTILUnitGetClass(ptItem));
#line 507
				D2ASSERT(ptStats);
				if (ptStats->alternategfx)
					return ptStats->alternategfx;
				return ptStats->code;
			}
#line 512
			D2ASSERT(0);
		}
	}
	else if (dwKey == GFXTOKEN_BOW && eComponent == 5)
		return GFXTOKEN_LIT;
	if (StatsGetState(ptUnit, 101) && eComponent == 7 && INVENTORYFindShieldInHands(GFXUTILUnitGetDrawInventory(ptUnit), 0))
		return GFXTOKEN_HSH;
	return 0;
}

static BOOL __fastcall sGetCelContextInfo(UNIT *ptUnit, D2CELCONTEXT *ptCelContext, DWORD *pdwArg3, DWORD dwMode)
{
	DWORD dwType;
	DWORD dwIndex;
	GFXCOFNODE *ptUnitCofNode;
	BYTE *lpbCofData;
	GFXINFO *ptGfxInfo;
	GFXCOFLAYER *ptCofActionData;
	BOOL bFound;
	DWORD nLayers, i;
	BYTE bVariation;
	BYTE abArmor[6];
	UNIT *ptItem;
	MONSTATS *ptMonStats;
	union
	{
		DWORD dw;
		char ac[4];
	} uWClass;

	dwType = 6;
	if (ptUnit)
	{
		ptCelContext->dwClassId = GFXUTILUnitGetClass(ptUnit);
		if (dwMode == (DWORD)-1)
			dwMode = GFXUTILUnitGetMode(ptUnit);
		ptCelContext->dwMode = dwMode;
		dwType = GFXUTILUnitGetType(ptUnit);
		ptCelContext->dwUnitType = dwType;
	}
	else
		ptCelContext->dwUnitType = dwType;
	if (dwType != UNIT_PLAYER && dwType != UNIT_MONSTER && dwType != UNIT_OBJECT)
	switch (dwType)
	{
	case UNIT_MISSILE:
	{
		UNIT *hUnit = ptUnit;
		MISSILESTXT *ptStats;

#line 160
		D2ASSERT(hUnit);
#line 161
		D2ASSERT(GFXUTILUnitGetType(hUnit) == UNIT_MISSILE);
		ptStats = (MISSILESTXT *)MissileTblsGetMissile(GFXUTILUnitGetClass(hUnit));
#line 164
		D2ASSERT(ptStats);
		ptCelContext->tUnitInfo.pszFileName = ptStats->CelFile;
		return TRUE;
	}
	case UNIT_ITEM:
		GFXUTILItemGetPictureMode(ptUnit, &ptCelContext->dwMode);
		return sGetItemContextFileName(ptUnit, ptCelContext);
	case 6:
		return GfxUtilOverlayContext(ptCelContext);
	default:
#line 748
		D2FATAL("[sGetCelContextInfo] This should never happen.\n");
	}

	ptCelContext->tUnitInfo.dwComponentToken = sgadwGfxCompCodes[ptCelContext->bComponent];
	ptCelContext->tUnitInfo.dwWClassToken = COMPOSITGetUnitWeaponClassRaw((DWORD)ptUnit, GFXUTILUnitGetDrawInventory(ptUnit), (DWORD)&dwIndex, ptCelContext->dwMode, 0);
	ptUnitCofNode = GfxUnitFindCofNode(ptUnit, ptCelContext->tUnitInfo.dwWClassToken, ptCelContext->dwMode);
	if (!ptUnitCofNode)
		ptUnitCofNode = GfxUnitLoadCofNode(ptUnit, ptCelContext->tUnitInfo.dwWClassToken, ptCelContext->dwMode);
#line 765
	D2ASSERT(ptUnitCofNode);
	lpbCofData = GfxUnitFindCofData(ptUnit, ptCelContext->dwMode);
#line 767
	D2ASSERT(lpbCofData);
	*pdwArg3 = (DWORD)-1;
	ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_LIT;
	ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);
#line 774
	D2ASSERT(ptGfxInfo);
	ptCelContext->tUnitInfo.dwUnitToken = GFXUTILUnitGetToken(ptUnit);
	ptCofActionData = ((GFXCOFHEADER *)lpbCofData)->atLayers;
	nLayers = ((GFXCOFHEADER *)lpbCofData)->bNumLayers;
	bFound = FALSE;
	for (i = 0; i < nLayers; i++)
	{
#line 787
		D2ASSERT(ptCofActionData->bComponent < NUM_COMPONENTS);
		if (ptCofActionData->bComponent == ptCelContext->bComponent)
		{
			bFound = TRUE;
			break;
		}
		ptCofActionData++;
	}
	if (!bFound)
		return FALSE;

	switch (dwType)
	{
	case UNIT_MONSTER:
		ptCelContext->tUnitInfo.dwModeToken = sgadwGfxMonModeCodes[ptCelContext->dwMode];
		bVariation = ptUnit->abComponentVariations[ptCofActionData->bComponent];
		if (ptCelContext->dwMode != 0 && ptCelContext->dwMode != 12)
			ptCelContext->tUnitInfo.dwVariantToken = MonsterRandGetComponentCode(ptUnit, ptCofActionData->bComponent, bVariation);
		else
		{
			ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptCelContext->dwClassId);
#line 803
			D2ASSERT(ptMonStats);
			if (ptMonStats->CompositeDeath)
				ptCelContext->tUnitInfo.dwVariantToken = MonsterRandGetComponentCode(ptUnit, ptCofActionData->bComponent, bVariation);
		}
		break;
	case UNIT_PLAYER:
		if (ptUnit == UnitGetPlayer())
			ptCelContext->bUnitFlags |= 8;
		if (ptUnit->eType == UNIT_MONSTER && ptUnit->dwClassId == 356 && !GFXUTILUnitGetDrawInventory(ptUnit))
			return FALSE;
		ptCelContext->tUnitInfo.dwModeToken = sgadwGfxPlrModeCodes[ptCelContext->dwMode];
		GFXUTILUnitGetTorsoArmor(ptUnit, FALSE, abArmor);
		ptItem = (UNIT *)INVENTORYGetBodyLocItem(GFXUTILUnitGetDrawInventory(ptUnit), ptCelContext->bComponent);
		if (D2CommonCOMPOSITTestSlotMember(ptCelContext->bComponent))
		{
			if (ptCelContext->dwMode == 17 || ptCelContext->dwMode == 0)
				ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_LIT;
			else
				ptCelContext->tUnitInfo.dwVariantToken =
					sgadwGfxArmorCodes[COMPOSITGetComponentByte(ptCelContext->bComponent, abArmor)];
		}
		else
		{
			ptCelContext->tUnitInfo.dwVariantToken = GfxUtilWeaponToken(ptUnit, ptCelContext->bComponent);
			if (ptItem && D2CommonITEMSTestEffectsActive(ptItem))
			{
				if (!ptCelContext->tUnitInfo.dwVariantToken)
					ptCelContext->tUnitInfo.dwVariantToken = ITEMSGetTypeAlternateGfxOrCode(ptItem);
			}
			else if (!ptCelContext->tUnitInfo.dwVariantToken)
				ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_LIT;
		}
		if (!ptCelContext->tUnitInfo.dwVariantToken)
		{
#line 870
			D2FATAL("[sGetCelContextInfo] This should not happen.\n");
		}
		break;
	case UNIT_OBJECT:
		ptCelContext->tUnitInfo.dwModeToken = sgadwGfxObjModeCodes[ptCelContext->dwMode];
		break;
	}

	uWClass.dw = 0;
	uWClass.ac[0] = ptCofActionData->szWClass[0] ? ptCofActionData->szWClass[0] : ' ';
	uWClass.ac[1] = ptCofActionData->szWClass[1] ? ptCofActionData->szWClass[1] : ' ';
	uWClass.ac[2] = ptCofActionData->szWClass[2] ? ptCofActionData->szWClass[2] : ' ';
	uWClass.ac[3] = ptCofActionData->szWClass[3] ? ptCofActionData->szWClass[3] : ' ';
	ptCelContext->tUnitInfo.dwWClassToken = uWClass.dw;
#line 896
	D2ASSERT(ptCelContext->tUnitInfo.dwComponentToken);
#line 897
	D2ASSERT(ptCelContext->tUnitInfo.dwUnitToken);
#line 898
	D2ASSERT(ptCelContext->tUnitInfo.dwWClassToken);
	if (!ptCelContext->tUnitInfo.dwVariantToken)
		ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_XXX;
	if (!ptCelContext->tUnitInfo.dwModeToken)
		ptCelContext->tUnitInfo.dwModeToken = GFXTOKEN_XXX;
	{
		DWORD dwTokenIndex;

		if (ptCelContext->tUnitInfo.dwVariantToken && ItemTblsFindItemByCode(ptCelContext->tUnitInfo.dwVariantToken, &dwTokenIndex))
			*pdwArg3 = dwTokenIndex;
	}
	return TRUE;
}

DWORD __fastcall GFXUTILUnitGetCelContext(D2CELCONTEXT *ptCelContext, UNIT *ptUnit, DWORD dwCelFile, DWORD dwDirection, DWORD dwFrame, DWORD *pdwArg6, BYTE bComponent, DWORD dwMode)
{
	ptCelContext->hCelFile = (HCELFILE)dwCelFile;
	ptCelContext->dwDirection = dwDirection;
	ptCelContext->dwFrame = dwFrame;
	ptCelContext->bComponent = bComponent;
	return sGetCelContextInfo(ptUnit, ptCelContext, pdwArg6, dwMode);
}

DWORD __fastcall GFXUTILPopSlotGetCelContext(D2CELCONTEXT *ptCelContext, DWORD dwDirection, DWORD dwFrame, int eComponent, DWORD dwMode, DWORD dwWClass, GFXCOFDATA *ptCofData, MONPOPSLOT *ptSlot, MONSTATS *ptUnused9, DWORD dwVariation)
{
	TOKENTXT *ptToken;
	BYTE *lpbCofData;
	GFXCOFLAYER *ptCofActionData;
	MONSTATS *ptMonStats;
	DWORD nLayers, i;
	BYTE bVariation;
	union
	{
		DWORD dw;
		char ac[4];
	} uWClass;

	ptCelContext->dwFrame = dwFrame;
	ptCelContext->dwDirection = dwDirection;
	ptCelContext->bComponent = (BYTE)eComponent;
#line 954
	D2ASSERT(dwWClass);
#line 955
	D2ASSERT(ptCofData);
	ptCelContext->dwClassId = (DWORD)ptSlot->nClass;
	ptCelContext->dwUnitType = 1;
	ptCelContext->dwMode = dwMode;
	ptCelContext->tUnitInfo.dwComponentToken = sgadwGfxCompCodes[(BYTE)eComponent];
	ptCelContext->tUnitInfo.dwWClassToken = dwWClass;
	ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_LIT;
	ptToken = (TOKENTXT *)TokTblsGetMonsterToken(ptSlot->nClass, 0);
#line 966
	D2ASSERT(ptToken);
	ptCelContext->tUnitInfo.dwUnitToken = ptToken->token;
	lpbCofData = ptCofData->lpbData;
#line 971
	D2ASSERT(lpbCofData);
	nLayers = ((GFXCOFHEADER *)lpbCofData)->bNumLayers;
	ptCofActionData = ((GFXCOFHEADER *)lpbCofData)->atLayers;
	for (i = 0; ; ptCofActionData++, i++)
	{
		if (i >= nLayers)
			return 0;
#line 982
		D2ASSERT(ptCofActionData->bComponent < NUM_COMPONENTS);
		if (ptCofActionData->bComponent == ptCelContext->bComponent)
			break;
	}
	ptCelContext->tUnitInfo.dwModeToken = sgadwGfxMonModeCodes[ptCelContext->dwMode];
	if (ptCofActionData->bComponent == ptSlot->abVariations[dwVariation * 2])
	{
		bVariation = ptSlot->abVariations[dwVariation * 2 + 1];
		if (ptCelContext->dwMode == 0 || ptCelContext->dwMode == 12)
		{
			ptMonStats = (MONSTATS *)MonsterTblsGetStats(ptCelContext->dwClassId);
#line 996
			D2ASSERT(ptMonStats);
			if (ptMonStats->CompositeDeath)
				ptCelContext->tUnitInfo.dwVariantToken = MonsterRandGetClassComponentCode(ptCelContext->dwClassId, ptCofActionData->bComponent, bVariation);
		}
		else
			ptCelContext->tUnitInfo.dwVariantToken = MonsterRandGetClassComponentCode(ptCelContext->dwClassId, ptCofActionData->bComponent, bVariation);
	}
	else if (!dwVariation)
		ptCelContext->tUnitInfo.dwVariantToken
			= MonsterRandGetClassComponentCode(ptCelContext->dwClassId, ptCofActionData->bComponent, dwVariation);
	uWClass.dw = 0;
	uWClass.ac[0] = ptCofActionData->szWClass[0] ? ptCofActionData->szWClass[0] : ' ';
	uWClass.ac[1] = ptCofActionData->szWClass[1] ? ptCofActionData->szWClass[1] : ' ';
	uWClass.ac[2] = ptCofActionData->szWClass[2] ? ptCofActionData->szWClass[2] : ' ';
	uWClass.ac[3] = ptCofActionData->szWClass[3] ? ptCofActionData->szWClass[3] : ' ';
	ptCelContext->tUnitInfo.dwWClassToken = uWClass.dw;
#line 1029
	D2ASSERT(ptCelContext->tUnitInfo.dwComponentToken);
#line 1030
	D2ASSERT(ptCelContext->tUnitInfo.dwUnitToken);
#line 1031
	D2ASSERT(ptCelContext->tUnitInfo.dwWClassToken);
	if (!ptCelContext->tUnitInfo.dwVariantToken)
		ptCelContext->tUnitInfo.dwVariantToken = GFXTOKEN_XXX;
	if (!ptCelContext->tUnitInfo.dwModeToken)
		ptCelContext->tUnitInfo.dwModeToken = GFXTOKEN_XXX;
	return 1;
}

GFXCOFHEADER *__fastcall GFXUTILCofGetHeader(BYTE *lpbCofData)
{
#line 1072
	D2ASSERT(lpbCofData);
	return (GFXCOFHEADER *)lpbCofData;
}

DWORD __fastcall GFXUTILCofHasLayerDrawMode(BYTE *lpbCofData, int eComponent)
{
	DWORD dwRet, i;
	GFXCOFHEADER *ptHeader;

#line 1083
	D2ASSERT(lpbCofData);
#line 1084
	D2ASSERT(eComponent < NUM_COMPONENTS);
	dwRet = 0;
	ptHeader = (GFXCOFHEADER *)lpbCofData;
	lpbCofData = (BYTE *)ptHeader->atLayers;
	for (i = 0; i < ptHeader->bNumLayers; lpbCofData += sizeof(GFXCOFLAYER), i++)
		if ((int)((GFXCOFLAYER *)lpbCofData)->bComponent == eComponent)
		{
			dwRet = ((GFXCOFLAYER *)lpbCofData)->bHasDrawMode;
			break;
		}
	return dwRet;
}

DWORD __fastcall GFXUTILCofTestLayerShadow(BYTE *lpbCofData, int eComponent)
{
	GFXCOFHEADER *ptHeader;
	DWORD i, dwRet;

#line 1107
	D2ASSERT(lpbCofData);
#line 1108
	D2ASSERT(eComponent < NUM_COMPONENTS);
	dwRet = 0;
	ptHeader = (GFXCOFHEADER *)lpbCofData;
	lpbCofData = (BYTE *)ptHeader->atLayers;
	for (i = 0; i < ptHeader->bNumLayers; lpbCofData += sizeof(GFXCOFLAYER), i++)
		if ((int)((GFXCOFLAYER *)lpbCofData)->bComponent == eComponent)
		{
			dwRet = ((GFXCOFLAYER *)lpbCofData)->bShadow;
			break;
		}
	return dwRet;
}

DWORD __fastcall GFXUTILCofTestLayerSelect(BYTE *lpbCofData, int eComponent)
{
	GFXCOFHEADER *ptHeader;
	DWORD i, dwRet;

#line 1131
	D2ASSERT(lpbCofData);
#line 1132
	D2ASSERT(eComponent < NUM_COMPONENTS);
	dwRet = 0;
	ptHeader = (GFXCOFHEADER *)lpbCofData;
	lpbCofData = (BYTE *)ptHeader->atLayers;
	for (i = 0; i < ptHeader->bNumLayers; lpbCofData += sizeof(GFXCOFLAYER), i++)
		if ((int)((GFXCOFLAYER *)lpbCofData)->bComponent == eComponent)
		{
			dwRet = ((GFXCOFLAYER *)lpbCofData)->bSelectable;
			break;
		}
	return dwRet;
}

BYTE *__fastcall GFXUTILCofGetFrameComponents(BYTE *lpbCofData, DWORD dwDirection, DWORD dwFrame)
{
	BYTE *lpbFirstByte;
	DWORD dwLayers, dwFrames;

#line 1156
	D2ASSERT(lpbCofData);
	dwFrames = ((GFXCOFHEADER *)lpbCofData)->bNumFrames;
	dwLayers = ((GFXCOFHEADER *)lpbCofData)->bNumLayers;
	lpbFirstByte = (BYTE *)((GFXCOFHEADER *)lpbCofData)->atLayers + dwLayers * sizeof(GFXCOFLAYER) + dwFrames
		+ (dwDirection * dwFrames + dwFrame) * dwLayers;
#line 1164
	D2ASSERT(lpbFirstByte);
	return lpbFirstByte;
}

DWORD __fastcall GFXUTILCofGetLayerDrawMode(BYTE *lpbCofData, int eComponent)
{
	GFXCOFHEADER *ptHeader;
	DWORD i;

#line 1174
	D2ASSERT(lpbCofData);
#line 1175
	D2ASSERT(eComponent < NUM_COMPONENTS);
	ptHeader = (GFXCOFHEADER *)lpbCofData;
	lpbCofData = (BYTE *)ptHeader->atLayers;
	for (i = 0; i < ptHeader->bNumLayers; lpbCofData += sizeof(GFXCOFLAYER), i++)
		if ((int)((GFXCOFLAYER *)lpbCofData)->bComponent == eComponent)
			return ((GFXCOFLAYER *)lpbCofData)->bDrawMode;
#line 1187
	D2ASSERT(0);
	return ((GFXCOFLAYER *)lpbCofData)->bDrawMode;
}

BOOL __fastcall GFXUTILUnitHasSets(UNIT *ptUnit)
{
	DWORD i;
	BOOL fRet = FALSE;

	for (i = 0; i < sgdwGfxUnitTypes; i++)
		if (GFXUTILUnitGetType(ptUnit) == sgadwGfxUnitTypes[i])
		{
			fRet = TRUE;
			break;
		}
	return fRet;
}

BYTE __fastcall GFXUTILUnitGetModeLoaded(UNIT *ptUnit, int eComponent)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);

#line 1215
	D2ASSERT(ptGfxInfo);
	return ptGfxInfo->atComponent[eComponent].bLoaded;
}

void __fastcall GFXUTILUnitSetModeLoaded(UNIT *ptUnit, int eComponent, BYTE bValue)
{
	GFXINFO *ptGfxInfo = (GFXINFO *)UnitGetGfx(ptUnit);

#line 1228
	D2ASSERT(ptGfxInfo);
	ptGfxInfo->atComponent[eComponent].bLoaded = bValue;
}

static inline DWORD sGFXGetBaseDirections(UNIT *ptUnit, DWORD dwMode)
{
	DWORD dwType = 6;
	UNIT *ptPlayer;
	DWORD dwClass;
	DWORD dwDirections;
	GFXCLASSSETS *ptGfxUse;

	ptPlayer = UnitGetPlayer();
	dwClass = GFXUTILUnitGetClass(ptUnit);
	if (ptUnit)
		dwType = GFXUTILUnitGetType(ptUnit);
	switch (dwType)
	{
	case UNIT_PLAYER:
		if (ptUnit == ptPlayer && !sgdwNeedPlayDisc)
			dwDirections = 16;
		else
			dwDirections = 8;
		break;
	case UNIT_MONSTER:
	{
		TOKENTXT *ptStats;

		if (dwMode == (DWORD)-1)
			dwMode = GFXUTILUnitGetMode(ptUnit);
		ptStats = (TOKENTXT *)TokTblsGetMonsterToken(dwClass, 0);
#line 650
		D2ASSERT(ptStats);
		dwDirections = (&ptStats->DT_Dir)[dwMode];
		if (dwDirections == 8)
		{
			ptGfxUse = GfxGetMonsterClassSets(dwClass);
#line 656
			D2ASSERT(ptGfxUse);
			if (!ptGfxUse->adwLoaded[dwMode])
				dwDirections = 4;
		}
		break;
	}
	case UNIT_OBJECT:
	case UNIT_ITEM:
		dwDirections = 1;
		break;
	case UNIT_MISSILE:
	{
		MISSILESTXT *ptStats = (MISSILESTXT *)MissileTblsGetMissile(dwClass);

#line 671
		D2ASSERT(ptStats);
		dwDirections = ptStats->NumDirections;
		break;
	}
	case 5:
#line 677
		D2FATAL("[sGFXGetBaseDirections] RoomTiles should never get in here.\n");
	case 6:
		dwDirections = GFXUTILOverlayGetDirections(dwClass);
		break;
	default:
#line 685
		D2FATAL("[sGFXGetBaseDirections] This should never happen.\n");
	}
	return dwDirections;
}

static void sGFXSnapDirection(DWORD *pnDirection, DWORD nGameDirections, DWORD dwDirections)
{
	DWORD dwIndex;

	dwIndex = *pnDirection * nGameDirections >> 6;
	*pnDirection = (DWORD)D2CMPCelConvertDirection(dwIndex, nGameDirections, dwDirections, 0) * 64 / nGameDirections;
}

static void sGFXConvertDirection(DWORD *pnDirection, DWORD dwDirections, DWORD dwGameDirections)
{
	if (dwGameDirections == 8)
	{
		if (dwDirections == 4)
			sGFXSnapDirection(pnDirection, 8, dwDirections);
	}
	else if (dwGameDirections == 16 && dwDirections == 8)
		sGFXSnapDirection(pnDirection, 16, dwDirections);
}

static void sGFXSetDeathDirection(DWORD dwDirection, BOOL fConvertDirection, UNIT *ptUnit, DWORD dwDirections, DWORD dwGameDirections)
{
	DWORD dwType, dwUnitMode;

	if (!fConvertDirection)
		return;
	dwType = GFXUTILUnitGetType(ptUnit);
	if (dwType == UNIT_PLAYER || dwType == UNIT_MONSTER)
	{
		dwUnitMode = GFXUTILUnitGetMode(ptUnit);
		switch (dwType)
		{
		case UNIT_PLAYER:
			if ((dwUnitMode == 0 || dwUnitMode == 17) && dwDirections != dwGameDirections)
				PathSetFacingImmediate(ptUnit->ptPath, dwDirection);
			break;
		case UNIT_MONSTER:
			if ((dwUnitMode == 0 || dwUnitMode == 12) && dwDirections != dwGameDirections)
				PathSetFacingImmediate(ptUnit->ptPath, dwDirection);
			sgdw1017cda0++;
			break;
		}
	}
}

void __fastcall GFXUTILUnitUpdateDirection(UNIT *ptUnit, DWORD dwMode, DWORD *pnDirection, DWORD *pdwArg4, DWORD *pdwArg5, DWORD dwDirections, BOOL fConvertDirection)
{
#line 1326
	D2ASSERT(*pnDirection < CELFILE_NUMGAMEDIRECTIONS);
	*pdwArg5 = sGFXGetBaseDirections(ptUnit, dwMode);
	if (fConvertDirection)
	{
		sGFXConvertDirection(pnDirection, *pdwArg5, dwDirections);
		sGFXSetDeathDirection(*pnDirection, fConvertDirection, ptUnit, *pdwArg5, dwDirections);
	}
	*pdwArg4 = D2CMPCelGetDirectionIndex(*pnDirection, dwDirections);
}

static DWORD __fastcall GFXUTILOverlayGetDirections(DWORD eOverlay)
{
	OVERLAYTXT *ptStats = (OVERLAYTXT *)OverlayTblsGetOverlay(eOverlay);

#line 483
	D2ASSERT(ptStats);
	return ptStats->NumDirections;
}

int __fastcall GFXUTILUnitCountComponentCels(UNIT *ptUnit, GFXCOFHEADER *ptCofHeader, BYTE *lpbCompByte, int *pnMax, DWORD dwDirection, DWORD dwFrame)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	int nCount, i, j, eComponent, nY;

	nCount = 0;
	for (i = 0; i < (int)ptCofHeader->bNumLayers; i++)
	{
		eComponent = lpbCompByte[i];
#line 1352
		D2ASSERT(eComponent < NUM_COMPONENTS);
		memset(&tCelContext, 0, sizeof(tCelContext));
		tCelContext.hCelFile = NULL;
		tCelContext.dwDirection = dwDirection;
		tCelContext.dwFrame = dwFrame;
		tCelContext.bComponent = (BYTE)eComponent;
		if (sGetCelContextInfo(ptUnit, &tCelContext, &dwOut, (DWORD)-1) && D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1) && tCelContext.hCel)
		{
			nY = D2CMPCelGetOffsetY(tCelContext.hCel);
			nY -= ScrollGetOffsetY();
			nY += (int)UnitGetScreenY(ptUnit);
			if (nY > *pnMax)
				*pnMax = nY;
			nCount++;
		}
	}
	return nCount;
}

BOOL __fastcall GFXUTILUnitGetOwnDrawMode(UNIT *ptUnit, int eComponent, int *pnDrawMode, DWORD dwIndex)
{
	ITEMSTXT *ptStats;
	DWORD hNode;
	DWORD hItem;

	if (GFXUTILUnitGetType(ptUnit) == UNIT_MONSTER)
	{
		switch (GFXUTILUnitGetClass(ptUnit))
		{
		case 291:
			if (ptUnit->ptInventory)
			{
				for (hNode = (DWORD)INVENTORYGetCategoryListHead(ptUnit->ptInventory); hNode; hNode = D2CommonINVENTORYNodeGetNext(hNode))
				{
					hItem = D2CommonINVENTORYNodeGetKeyA(hNode);
#line 1414
					if (hItem && ITEMSDataTestFlagsDebug(hItem, 4194304))
					{
						*pnDrawMode = 1;
						return TRUE;
					}
				}
			}
			break;
		case 295:
			*pnDrawMode = 1;
			return TRUE;
		}
	}
	if (dwIndex != (DWORD)-1)
	{
		ptStats = (ITEMSTXT *)ItemTblsGetItemStats(dwIndex);
		if (ptStats && ptStats->transparent)
		{
			*pnDrawMode = ptStats->transtbl;
			return TRUE;
		}
	}
	if (GFXUTILUnitGetType(ptUnit) == UNIT_PLAYER)
	{
		switch (eComponent)
		{
		case 5:
			hItem = INVENTORYGetBodyLocItem(GFXUTILUnitGetDrawInventory(ptUnit), 5);
#line 1453
			if (hItem && ITEMSDataTestFlagsDebug(hItem, 4194304))
			{
				*pnDrawMode = 1;
				return TRUE;
			}
			break;
		case 6:
			hItem = INVENTORYGetBodyLocItem(GFXUTILUnitGetDrawInventory(ptUnit), 6);
#line 1463
			if (hItem && ITEMSDataTestFlagsDebug(hItem, 4194304))
			{
				*pnDrawMode = 1;
				return TRUE;
			}
			break;
		case 7:
			hItem = INVENTORYGetBodyLocItem(GFXUTILUnitGetDrawInventory(ptUnit), 7);
#line 1473
			if (hItem && ITEMSDataTestFlagsDebug(hItem, 4194304))
			{
				*pnDrawMode = 2;
				return TRUE;
			}
			break;
		}
	}
	return FALSE;
}

BYTE *__fastcall GFXUTILUnitGetComponentColors(UNIT *ptUnit, int eComponent, BYTE *pbShift)
{
	UNIT *ptItem;
	BYTE *pbColors;
	BYTE bTransform;

#line 1495
	D2ASSERT(eComponent < NUM_COMPONENTS);
	if (!ptUnit || GFXUTILUnitGetType(ptUnit) != UNIT_PLAYER)
		return pbShift;
	ptItem = (UNIT *)INVENTORYGetBodyLocItem(GFXUTILUnitGetDrawInventory(ptUnit), eComponent);
	if (!ptItem)
	{
		if (eComponent == 1 || !D2CommonCOMPOSITTestSlotMember(eComponent))
			return pbShift;
		ptItem = (UNIT *)INVENTORYGetBodyLocItem(GFXUTILUnitGetDrawInventory(ptUnit), 1);
		if (!ptItem)
			return pbShift;
	}
	if (ITEMSGetTypeAlternateGfxOrCode(ptItem) == GFXTOKEN_LIT)
		return NULL;
	pbColors = ITEMSGetColorTransform(ptUnit, ptItem, &bTransform, 0);
	if (pbColors)
		return pbColors;
	return pbShift;
}

DWORD __fastcall GFXUTILUnitTestComponentSelect(UNIT *ptUnit, int eComponent)
{
	int nX, nY;
	DWORD dwIndex;
	DWORD dwKey;
	GFXCOFNODE *ptUnitCofNode;
	BYTE *lpbCofData;

	if (D2GfxGetPerspective())
	{
		D2GfxScaleProjectPoint(UnitGetXFixed(ptUnit), UnitGetYFixed(ptUnit), 0, &nX, &nY);
		switch (ScrollGetSplit())
		{
		case 1:
			nX -= gnScreenWidth / 4;
			break;
		case 2:
			nX += gnScreenWidth / 4;
			break;
		}
	}
	else
	{
		nX = (int)UnitGetScreenX(ptUnit) - ScrollGetOffsetX();
		nY = (int)UnitGetScreenY(ptUnit) - ScrollGetOffsetY();
	}
	if (!GfxUnitTestOnScreen(ptUnit, nX, nY, 0, FALSE))
		return 0;
	dwKey = COMPOSITGetUnitWeaponClassRaw((DWORD)ptUnit, GFXUTILUnitGetDrawInventory(ptUnit), (DWORD)&dwIndex, (DWORD)-1, 1);
	ptUnitCofNode = GfxUnitFindCofNode(ptUnit, dwKey, (DWORD)-1);
	if (!ptUnitCofNode)
		ptUnitCofNode = GfxUnitLoadCofNode(ptUnit, dwKey, (DWORD)-1);
#line 1574
	D2ASSERT(ptUnitCofNode);
	lpbCofData = GfxUnitFindCofData(ptUnit, GFXUTILUnitGetMode(ptUnit));
#line 1576
	D2ASSERT(lpbCofData);
	return GFXUTILCofTestLayerSelect(lpbCofData, eComponent);
}

DWORD __fastcall GFXUTILGetOverlayAnimLength(UNIT *ptUnit, GFXOVERLAY *ptOverlay)
{
	D2CELCONTEXT tCelContext;
	DWORD dwOut;
	DWORD dwFrame, dwDirection;

	memset(&tCelContext, 0, sizeof(tCelContext));
	tCelContext.dwOverlayClass = (DWORD)ptOverlay->eClass;
	dwFrame = (DWORD)ptOverlay->nAnimPos;
	dwDirection = UnitGetPathFlagByte(ptUnit);
	tCelContext.hCelFile = NULL;
	tCelContext.dwDirection = dwDirection;
	tCelContext.dwFrame = dwFrame;
	tCelContext.bComponent = 1;
	if (!sGetCelContextInfo(NULL, &tCelContext, &dwOut, (DWORD)-1))
		return 1;
	if (!D2CMPSpriteCacheGetContextCel(&tCelContext, 0, 1))
		return 1;
	return tCelContext.dwCelsPerDirection << 8;
}
