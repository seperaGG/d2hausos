#include <windows.h>
#include <stdio.h>
#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Game\\PLAYER\\PlrSave.cpp"
#include "D2Macros.h"
#include "../GAME/Arena.h"
#include "../GAME/Clients.h"
#include "../GAME/Event.h"
#include "../GAME/Game.h"
#include "../GAME/SCmd.h"
#include "../ITEMS/ItemMode.h"
#include "../ITEMS/Items.h"
#include "../OBJECTS/ObjMode.h"
#include "Player.h"
#include "PlayerPets.h"
#include "PlrMsg.h"
#include "PlrSave.h"
#include "PlrTrade.h"
#include "../QUESTS/QUESTS.h"
#include "../QUESTS/a4q3.h"
#include "../QUESTS/a2q3.h"
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../GUILDS/Guilds.h"
#include "../SKILLS/Skills.h"
#include "Fog.imports.h"
#include "UnitStat.h"

#define UNIT_PLAYER			0
#define DIABLO2_NUMACTS		4
#define SAVE_MAGIC			0xAA55AA55
#define SAVE_VERSION		89
#define SAVE_TAG_ITEMS		19786
#define ITEMSAVE_PACKED		25
#define ITEMSAVE_BUFFER		64
#define ITEMSAVE_FLAG_NEW	1048576
#define ITEMSAVE_FLAG_COMPACT	2097152
#define ITEMSAVE_EAR_CODE	544366949
#define SAVE_BUFFER_SIZE	8192
#define IMODE_STORED			0
#define IMODE_EQUIP				1
#define IMODE_INBELT			2
#define IMODE_ONCURSOR			4
#define IMODE_SOCKETED			6

#pragma pack(push, 1)
struct SAVEQUESTS
{
 	DWORD		dwTag;
 	DWORD		dwField04;
 	WORD		wSize;
 	BYTE		abQuests[3][96];
};
struct SAVEWAYPOINTS
{
 	WORD		wTag;
 	DWORD		dwField02;
 	WORD		wSize;
 	BYTE		abWaypoints[3][24];
};
struct SAVEINTRO
{
 	WORD		wTag;
 	WORD		wSize;
 	DWORD		adwBits0[3][2];
 	DWORD		adwBits1[3][2];
};
struct SAVECORPSE
{
 	DWORD		field_00;
 	int			nX;
 	int			nY;
};
struct SAVEPET
{
 	WORD		wTag;
 	DWORD		dwSeed;
 	WORD		wHireId;
};
struct THIREABLESAVEEX
{
 	WORD		wTag;
 	DWORD		dwFlags;
 	DWORD		dwSeed;
 	WORD		wName;
 	WORD		wHireId;
 	DWORD		dwExperience;
};
struct SAVEHOTKEY
{
 	BYTE		bSkill;
 	BYTE		bHand;
 	DWORD		dwUnused;
};
struct SAVEHOTKEYS
{
 	SAVEHOTKEY	atKeys[8];
 	DWORD		dwSwapLeft;
 	DWORD		dwSwapRight;
};
#pragma pack(pop)

DWORD __fastcall ClientGetClass(CLIENT *ptClient);
void __fastcall ClientSetClass(CLIENT *ptClient, DWORD dwClass);
void __fastcall ClientSetFlags(CLIENT *ptClient, DWORD dwFlags);
void __fastcall ClientSetPlayerUnit(CLIENT *ptClient, UNIT *hUnit);
BYTE __fastcall ClientGetCharTemplate(CLIENT *ptClient);
BYTE * __fastcall ClientGetBuffer(CLIENT *ptClient);
int __fastcall ClientGetBufferUsed(CLIENT *ptClient);
void __fastcall ClientSetBuffer(CLIENT *ptClient, const BYTE *pbData, int nSize);
DWORD __fastcall CRCCompute(const BYTE *pbData, DWORD dwSize);
void __fastcall ClientSetDataSending(CLIENT *ptClient);
void __fastcall ClientGetPair(CLIENT *ptClient, int nIndex, int *pnSkillId, DWORD *pdwHand, DWORD *pdwItemId);
void __fastcall ClientMarkNew(CLIENT *ptClient);
void __fastcall ClientSetGuildField(CLIENT *ptClient, WORD wValue);
void __fastcall ClientSetGuildTag(CLIENT *ptClient, const DWORD *pdwValue);
void __fastcall ClientSetGuildName(CLIENT *ptClient, const char *pszValue);
void __fastcall ClientSetGuildEmblem(CLIENT *ptClient, BYTE bEmblemIcon, BYTE bEmblemColor1, BYTE bEmblemColor2);
void __fastcall SCmdSendSkill(UNIT *hUnit, WORD wSkill, BYTE bSkillLevel, BYTE bRemove);
void __fastcall SCmdSendSystemMsg(CLIENT *ptClient, const SCMDSYSTEMMSG *pSystemMsg);
void __fastcall SCmdSendTradeEvent(CLIENT *ptClient, BYTE bValue);
void __fastcall SCmdSendAllCorpse(GAME *ptGame, DWORD dwUnitId, DWORD dwBodyId, BYTE bAdd);
void __fastcall PlrEvalInit(GAME *ptGame, UNIT *hPlayer, BYTE bAct);
void __fastcall PlrIntroGetMetBits(PLRINTRO *ptIntro, DWORD *pdwBits);
void __fastcall PlrIntroGetIntroducedBits(PLRINTRO *ptIntro, DWORD *pdwBits);
void __fastcall PlrIntroSetMetBits(PLRINTRO *ptIntro, const DWORD *pdwBits);
void __fastcall PlrIntroSetIntroducedBits(PLRINTRO *ptIntro, const DWORD *pdwBits);
UNIT * __fastcall PlrSaveRecreateItem(GAME *ptGame, ITEMSAVE *ptItemSave);
BYTE __fastcall ClientsGetWeaponSwitch(CLIENT *ptClient);
void __fastcall ClientsSetWeaponSwitch(CLIENT *ptClient, BYTE bSwitch);
void __fastcall SCmdSendWeaponSwitch(CLIENT *ptClient);
void __fastcall PlayerPetsSetData(UNIT *hPlayer, int eType, DWORD dwUnitId, PETDATA *ptData);
void __fastcall PlayerPetsRemoveUnit(GAME *ptGame, UNIT *hPlayer, UNIT *hPet);
void __fastcall MonsterAIHirelingSendStats(GAME *ptGame, UNIT *hPlayer, DWORD dwUnused);
void __fastcall MonsterAIHirelingLevelUp(GAME *ptGame, UNIT *hPlayer, UNIT *hHireling, int nLevel);
void __fastcall SUnitMsgUnitStat(UNIT *hUnit, WORD wStat, DWORD dwValue);
UNIT *__fastcall SUnitNpcRestoreHire(GAME *ptGame, UNIT *hPlayer, WORD wHire, DWORD dwSeed, DWORD dwHireClass, BOOL fDead);
void __fastcall MonsterRemoveEvents(GAME *ptGame, UNIT *hUnit);

struct ITEMBRIEF
{
 	DWORD		dwClassId;
 	WORD		wX;
 	WORD		wY;
 	BYTE		bMode;
 	BYTE		unobserved_09[20 - 9];
 	int			nSockets;
};
typedef struct ITEMBRIEF ITEMBRIEF;
UNIT *__fastcall ITEMSCreateFromBuffer(GAME *ptGame, GAMEROOM *hRoom, BYTE *pbData, int nSize, BOOL fSave, ITEMBRIEF *ptBrief, int *pnUsed, int nVersion);

struct HIRELINGTXT
{
 	int			id;
 	int			Class;
 	BYTE		unobserved_08[28 - 8];
 	int			exp_lvl;
 	BYTE		unobserved_20[328 - 32];
 	WORD		wNameFirst;
 	WORD		wNameLast;
};
typedef struct HIRELINGTXT HIRELINGTXT;

DWORD gdwPlrSaveEnabled = 1;

static const int sganSkillFirst[7] = { 6, 36, 66, 96, 126, 221, 251 };
static const int sganSkillCount[7] = { 30, 30, 30, 30, 30, 30, 30 };

#line 144
int __fastcall PlrMsgLoadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached)
{
	UNIT *hItem;

	if (pnAttached)
		*pnAttached = 0;
	hItem = PlrSaveRecreateItem(ptGame, ptItemSave);
	if (!hItem)
		return 12;
	switch (hItem->dwMode)
	{
	case IMODE_STORED:
	{
		DWORD dwX, dwY;
		BYTE bWidth, bHeight;

		UnitSetMode(hItem, IMODE_ONCURSOR);
		dwX = ptItemSave->dwX;
		dwY = ptItemSave->dwY;
		ITEMSGetTypeInvWidthHeight(hItem, &bWidth, &bHeight, D2_THIS_FILE, __LINE__);
		UnitSetX(hItem, dwX);
		UnitSetY(hItem, dwY);
		if (!ITEMSModePlaceCursorItem(ptGame, hUnit, hItem->dwId, UnitGetX(hItem), UnitGetY(hItem), FALSE, TRUE, NULL))
			return 12;
		break;
	}
	case IMODE_EQUIP:
	{
		int nResult;

		UnitSetMode(hItem, IMODE_ONCURSOR);
		if (!ITEMSModeEquipCursorItem(ptGame, hUnit, hItem->dwId, ptItemSave->bLocation, TRUE, &nResult))
			return 12;
		break;
	}
	case IMODE_INBELT:
	{
		int nResult;

		UnitSetMode(hItem, IMODE_ONCURSOR);
		UnitSetX(hItem, ptItemSave->dwX);
		UnitSetY(hItem, ptItemSave->dwY);
		if (!ITEMSModePutInBelt(ptGame, hUnit, hItem->dwId, ptItemSave->dwX, FALSE, &nResult))
			return 12;
		break;
	}
	case IMODE_ONCURSOR:
		UnitSetMode(hItem, IMODE_ONCURSOR);
		INVENTORYSetCursorItem(hUnit->ptInventory, hItem);
		if (!ITEMSModeSetHandItem(ptGame, hUnit, hItem))
			return 12;
		break;
	case IMODE_SOCKETED:
	{
		int nResult;

		UnitSetMode(hItem, IMODE_ONCURSOR);
		if (!ITEMSModeSocketGem(ptGame, hUnit, hItem->dwId, (*phParent)->dwId, &nResult, FALSE, TRUE, FALSE))
			return 12;
		break;
	}
	default:
		return 12;
	}
	if (ptItemSave->bNumItemsAttached > 0)
		*phParent = hItem;
	if (pnAttached)
		*pnAttached = ptItemSave->bNumItemsAttached;
	return 0;
}

UNIT * __fastcall PlrSaveRecreateItem(GAME *ptGame, ITEMSAVE *ptItemSave)
{
	ITEMCREATE tCreate;
	UNIT *hItem;
	int i;

	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.wVersion = ptItemSave->wVersion;
	tCreate.nLevel = ptItemSave->nLevelId;
	tCreate.dwClassId = ptItemSave->nId;
	tCreate.dwMode = ptItemSave->bMode;
	tCreate.wCreateFlags = 1;
	tCreate.ptGame = ptGame;
	tCreate.nX = ptItemSave->dwX;
	tCreate.nY = ptItemSave->dwY;
	tCreate.dwQuality = ptItemSave->bSpecMods;
	tCreate.nQuantity = ptItemSave->nValue;
	tCreate.nDurability = ptItemSave->dwDurability;
	tCreate.nMaxDurability = ptItemSave->dwMaxDurability;
	tCreate.dwSeed = ptItemSave->dwInitSeed;
	tCreate.hRoom = NULL;
	tCreate.dwItemSeed = ptItemSave->dwItemSeed;
	tCreate.dwFlags = ptItemSave->dwFlags;
	tCreate.dwFileIndex = ptItemSave->nModClass;
	tCreate.dwRecreate = 1;
	strcpy(tCreate.szName, ptItemSave->szPlayerName);
	tCreate.bEarLevel = ptItemSave->bEarLevel;
	hItem = ITEMSCreateFromRecord(ptGame, &tCreate, FALSE);
	if (!hItem)
		return hItem;
	ITEMSDataSetUniqueOrSetRow(hItem, ptItemSave->nModClass);
	ITEMSDataSetPage(hItem, ptItemSave->bPage);
	return hItem;
}

int __fastcall PlrSaveLoadItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hParent)
{
	int nResult;

	switch (hItem->dwMode)
	{
	case IMODE_STORED:
		UnitSetMode(hItem, IMODE_ONCURSOR);
		if (!ITEMSModePlaceCursorItem(ptGame, hUnit, hItem->dwId, UnitGetX(hItem), UnitGetY(hItem), FALSE, TRUE, NULL))
			return 12;
		break;
	case IMODE_EQUIP:
		UnitSetMode(hItem, IMODE_ONCURSOR);
		if (!ITEMSModeEquipCursorItem(ptGame, hUnit, hItem->dwId, ITEMSGetCategory(hItem), TRUE, &nResult))
			return 12;
		break;
	case IMODE_INBELT:
		UnitSetMode(hItem, IMODE_ONCURSOR);
		if (!ITEMSModePutInBelt(ptGame, hUnit, hItem->dwId, UnitGetX(hItem), FALSE, &nResult))
			return 12;
		break;
	case IMODE_ONCURSOR:
		UnitSetMode(hItem, IMODE_ONCURSOR);
		INVENTORYSetCursorItem(hUnit->ptInventory, hItem);
		if (!ITEMSModeSetHandItem(ptGame, hUnit, hItem))
			return 12;
		break;
	case IMODE_SOCKETED:
		UnitSetMode(hItem, IMODE_ONCURSOR);
		if (!ITEMSModeSocketGem(ptGame, hUnit, hItem->dwId, hParent->dwId, &nResult, FALSE, TRUE, FALSE))
			return 12;
		break;
	default:
		return 12;
	}
	return 0;
}

void __stdcall PlrSaveCharacterStd(GAME *ptGame, UNIT *hUnit, const char *pszName)
{
	PlrSaveCharacter(ptGame, hUnit, pszName, FALSE);
}

#define UnitGetStats(hUnit)	((hUnit)->hStats)

int __fastcall PlrSaveWriteHeader(GAME *ptGame, UNIT *hPlayer, const char *pszName, BYTE *pbBuffer, int nSize)
{
	SAVEHEADER tSaveHeader;
	CLIENT *hClient;
	int nSkillId;
	DWORD dwHand, dwItemId;
	void *hSkill;
	int nSkill;
	int i;

	if ((DWORD)nSize < sizeof(tSaveHeader))
	{
#line 527
		D2FATAL("Out of memory in save buffer.\n");
	}
	hClient = SUnitGetClient(hPlayer);
	memset(&tSaveHeader, 0, sizeof(tSaveHeader));
#line 561
	D2ASSERT(UnitGetStats ( hPlayer ));
	tSaveHeader.dwMagic = SAVE_MAGIC;
	tSaveHeader.dwVersion = SAVE_VERSION;
	strcpy(tSaveHeader.szName, pszName);
	tSaveHeader.wField1c = 319;
	tSaveHeader.wField1e = 16;
	tSaveHeader.wClass = (WORD)ClientGetClass(hClient);
	tSaveHeader.wSize = sizeof(tSaveHeader);
	tSaveHeader.wLevel = (WORD)StatsUnitGetValue(hPlayer, 12);
	tSaveHeader.dwFlags = ClientGetFlags(hClient);
	if (ptGame->bGameType)
		tSaveHeader.dwSeed = ptGame->dwSeed;
	else
		tSaveHeader.dwSeed = 0;
	if (ptGame->fExpansion)
		tSaveHeader.dwFlags |= 32;
	if (ClientsGetWeaponSwitch(SUnitGetClient(hPlayer)))
		tSaveHeader.dwFlags |= 65536;
	for (i = 0; i < 8; i++)
	{
		ClientGetPair(hClient, i, &nSkillId, &dwHand, &dwItemId);
		if (nSkillId >= 221)
			nSkillId -= 65;
		if (dwItemId != -1)
		{
			tSaveHeader.abHotkeys[i][0] = 255;
			tSaveHeader.abHotkeys[i][1] = 0;
		}
		else
		{
			tSaveHeader.abHotkeys[i][0] = (BYTE)nSkillId;
			tSaveHeader.abHotkeys[i][1] = (BYTE)dwHand;
		}
	}
	hSkill = (void *)UnitGetLeftSkill(hPlayer);
	if (hSkill)
	{
		nSkill = SkillsGetNodeType(hSkill);
		if (nSkill >= 221)
			nSkill -= 65;
		tSaveHeader.bLeftSkillId = (BYTE)nSkill;
	}
	hSkill = (void *)UnitGetRightSkill(hPlayer);
	if (hSkill)
	{
		nSkill = SkillsGetNodeType(hSkill);
		if (nSkill >= 221)
			nSkill -= 65;
		tSaveHeader.bRightSkillId = (BYTE)nSkill;
	}
	if (hClient)
	{
		tSaveHeader.bAct = ClientGetAct(hClient);
	}
#line 640
	D2ASSERT(tSaveHeader.bAct < NUM_ACTS);
	tSaveHeader.bAct |= (BYTE)(ptGame->bDifficultyLevel << 4);
	memset(tSaveHeader.abComponentGfx, 255, sizeof(tSaveHeader.abComponentGfx));
	memset(tSaveHeader.abComponentColors, 255, sizeof(tSaveHeader.abComponentColors));
	INVENTORYWriteSaveHeaderItems(hPlayer, &tSaveHeader);
	tSaveHeader.wGuildFlags = ClientGetGuildField(hClient);
	ClientGetGuildTag(hClient, &tSaveHeader.dwGuildTag);
	ClientGetGuildName(hClient, tSaveHeader.szGuildName);
	memcpy(pbBuffer, &tSaveHeader, sizeof(tSaveHeader));
	return sizeof(tSaveHeader);
}

static int PlrSaveWriteQuests(UNIT *hUnit, BYTE *pbBuffer, int nSize)
{
	SAVEQUESTS tQuests;
	PLRINFO *ptPlrInfo;
	int i;

	if ((DWORD)nSize < sizeof(tQuests))
	{
#line 686
		D2FATAL("Out of memory in save buffer.\n");
	}
	memset(&tQuests, 0, sizeof(tQuests));
	tQuests.dwTag = 560951127;
	tQuests.dwField04 = 6;
	tQuests.wSize = sizeof(tQuests);
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	for (i = 0; i < 3; i++)
		QuestRecordCopyOut(ptPlrInfo->apQuestRecords[i], tQuests.abQuests[i], 96, 1);
	memcpy(pbBuffer, &tQuests, sizeof(tQuests));
	return sizeof(tQuests);
}

int __fastcall PlrSaveWriteWaypoints(UNIT *hUnit, BYTE *pbBuffer, int nSize)
{
	SAVEWAYPOINTS tWaypoints;
	PLRINFO *ptPlrInfo;
	WORD *pwHistory;
	BYTE *pbRecord;
	int nLength, i;

	nLength = sizeof(tWaypoints);
	if ((DWORD)nSize < (DWORD)nLength)
	{
#line 734
		D2FATAL("Out of memory in save buffer.\n");
	}
	memset(&tWaypoints, 0, nLength);
	tWaypoints.wTag = 21335;
	tWaypoints.dwField02 = 1;
	tWaypoints.wSize = (WORD)nLength;
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	for (i = 0; i < 3; i++)
	{
		pwHistory = ptPlrInfo->apwWaypoints[i];
		pbRecord = &tWaypoints.abWaypoints[i][0];
		WaypointExportHistory(pwHistory, pbRecord);
	}
	memcpy(pbBuffer, &tWaypoints, nLength);
	return nLength;
}

int __fastcall PlrSaveWriteIntro(UNIT *hUnit, BYTE *pbBuffer, int nSize)
{
	SAVEINTRO tIntro;
	DWORD *pdwBits;
	int nLength, i;

	nLength = sizeof(tIntro);
	if ((DWORD)nSize < (DWORD)nLength)
	{
#line 781
		D2FATAL("Out of memory in save buffer.\n");
	}
	memset(&tIntro, 0, nLength);
	tIntro.wTag = 30465;
	tIntro.wSize = (WORD)nLength;
	for (i = 0; i < 3; i++)
	{
		pdwBits = tIntro.adwBits0[i];
		PlrIntroGetMetBits(((PLRINFO *)UnitGetPlrInfo(hUnit))->ptIntro[i], pdwBits);
		pdwBits = tIntro.adwBits1[i];
		PlrIntroGetIntroducedBits(((PLRINFO *)UnitGetPlrInfo(hUnit))->ptIntro[i], pdwBits);
	}
	memcpy(pbBuffer, &tIntro, nLength);
	return nLength;
}

int __fastcall PlrSaveWriteStats(UNIT *hUnit, BYTE *pbBuffer, int nSize)
{
	BYTE abBits[3];
	int anValues[16];
	int nValue, nCount, i;

	if ((DWORD)nSize < 67)
	{
#line 814
		D2FATAL("Out of memory in save buffer.\n");
	}
	*(WORD *)pbBuffer = 26215;
	pbBuffer += 2;
	memset(abBits, 0, 3);
	i = 0;
	nCount = 0;
	for (; i < 16; i++)
	{
		nValue = StatsUnitGetBaseValue(hUnit, i);
		if (nValue)
		{
			abBits[i / 8] |= (BYTE)(1 << (i & 7));
			anValues[nCount] = nValue;
			nCount++;
		}
	}
	memcpy(pbBuffer, abBits, 3);
	memcpy(pbBuffer + 3, anValues, nCount * 4);
	return nCount * 4 + 5;
}

int __fastcall PlrSaveWriteSkills(UNIT *hUnit, BYTE *pbBuffer, int nSize)
{
	CLIENT *hClient;
	int nClass, nSkill;

	if (nSize < 32)
	{
#line 923
		D2FATAL("Out of memory in save buffer.\n");
	}
	*(WORD *)pbBuffer = 26217;
	pbBuffer += 2;
	hClient = SUnitGetClient(hUnit);
#line 932
	D2ASSERT(hClient);
	nClass = (int)ClientGetClass(hClient);
	for (nSkill = sganSkillFirst[nClass]; nSkill < sganSkillFirst[nClass] + sganSkillCount[nClass]; nSkill++)
		*pbBuffer++ = (BYTE)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, nSkill, -1), 0);
	return sganSkillCount[nClass] + 2;
}

static __inline int PlrSavePackItem(GAME *ptGame, UNIT *hItem, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving)
{
	if (!hItem)
		return 0;
	if (hItem->dwFlags & 32768)
		return 0;
	if (!fTrade && fLeaving && !((BOOL (__fastcall *)(GAME *, UNIT *))GameCanReceiveSave)(ptGame, hItem))   /* FIT: names GameCanReceiveSave, the right function is INVENTORYModeCanSaveItem */
		return 0;
	return ITEMSPackItem(hItem, pbBuffer, nSize, TRUE, TRUE, FALSE);
}

static __inline int PlrSaveCountItems(void *hInventory)
{
	int nCount;
	void *ptNode;
	UNIT *hItem;

	nCount = 0;
	if (!hInventory)
		return 0;
	hItem = (UNIT *)INVENTORYGetCursorItem(hInventory);
	if (hItem && !(hItem->dwFlags & 32768))
		nCount = 1;
	for (ptNode = INVENTORYGetCategoryListHead(hInventory); ptNode; )
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		ptNode = (void *)INVENTORYNodeGetNext(ptNode);
		if (hItem && !(hItem->dwFlags & 32768))
			nCount++;
	}
	return nCount;
}

int __fastcall PlrSavePackItems(GAME *ptGame, INVENTORY *hInventory, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving)
{
	BYTE *pbStart;
	WORD *pwCount;
	WORD wCount;
	INVLISTNODE *ptNode;
	UNIT *hItem;
	UNIT *hFirst;
	UNIT *hLeft;
	UNIT *hRight;
	BYTE bLocation;
	int nLength;

	pbStart = pbBuffer;
	if (nSize < pbBuffer - pbStart + (int)sizeof(WORD))
		return pbBuffer - pbStart;
	*(WORD *)pbBuffer = SAVE_TAG_ITEMS;
	pbBuffer += sizeof(WORD);
	wCount = (WORD)PlrSaveCountItems(hInventory);
	if (nSize < pbBuffer - pbStart + (int)sizeof(WORD))
		return pbBuffer - pbStart;
	pwCount = (WORD *)pbBuffer;
	*pwCount = wCount;
	pbBuffer += sizeof(WORD);
	if (!hInventory)
		return pbBuffer - pbStart;
	for (ptNode = (INVLISTNODE *)INVENTORYGetCategoryListHead(hInventory); ptNode; ptNode = (INVLISTNODE *)INVENTORYNodeGetNext(ptNode))
	{
		hItem = (UNIT *)INVENTORYNodeGetKeyA(ptNode);
		bLocation = ITEMSGetCategory(hItem);
		if (INVENTORYNodeGetCategory(ptNode) == 3 && (bLocation == 4 || bLocation == 5))
			continue;
		nLength = PlrSavePackItem(ptGame, hItem, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
		pbBuffer += nLength;
		if (!nLength && wCount > 0)
			wCount--;
	}
	hFirst = (UNIT *)INVENTORYFindEquippedMatch((INVENTORY *)hInventory);
	hLeft = (UNIT *)INVENTORYGetLocSlot((INVENTORY *)hInventory, 4);
	hRight = (UNIT *)INVENTORYGetLocSlot((INVENTORY *)hInventory, 5);
	if (hFirst)
	{
		if (hLeft == hFirst)
		{
			nLength = PlrSavePackItem(ptGame, hLeft, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
			pbBuffer += nLength;
			if (!nLength && wCount > 0)
				wCount--;
			if (hRight)
			{
				nLength = PlrSavePackItem(ptGame, hRight, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
				pbBuffer += nLength;
				if (!nLength && wCount > 0)
					wCount--;
			}
		}
		else
		{
			nLength = PlrSavePackItem(ptGame, hRight, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
			pbBuffer += nLength;
			if (!nLength && wCount > 0)
				wCount--;
			if (hLeft)
			{
				nLength = PlrSavePackItem(ptGame, hLeft, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
				pbBuffer += nLength;
				if (!nLength && wCount > 0)
					wCount--;
			}
		}
	}
	else
	{
		if (hLeft)
		{
			nLength = PlrSavePackItem(ptGame, hLeft, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
			pbBuffer += nLength;
			if (!nLength && wCount > 0)
				wCount--;
		}
		if (hRight)
		{
			nLength = PlrSavePackItem(ptGame, hRight, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
			pbBuffer += nLength;
			if (!nLength && wCount > 0)
				wCount--;
		}
	}
	hItem = (UNIT *)INVENTORYGetCursorItem((INVENTORY *)hInventory);
	if (hItem)
	{
		nLength = PlrSavePackItem(ptGame, hItem, pbBuffer, nSize - (pbBuffer - pbStart), fTrade, fLeaving);
		pbBuffer += nLength;
		if (!nLength && wCount > 0)
			wCount--;
	}
	*pwCount = wCount;
	return pbBuffer - pbStart;
}

int __fastcall PlrSaveWriteItems(GAME *ptGame, UNIT *hUnit, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving)
{
	int nLength;
	INVENTORY *pInventory;

	if (fTrade && hUnit->eType == UNIT_PLAYER)
	{
		nLength = PlrTradeCopyItems(hUnit, pbBuffer, nSize);
		if (nLength)
			return nLength;
	}
	pInventory = hUnit->ptInventory;
	return PlrSavePackItems(ptGame, pInventory, pbBuffer, nSize, fTrade, fLeaving);
}

int __fastcall PlrSaveWriteCorpses(GAME *ptGame, UNIT *hUnit, BYTE *pbBuffer, int nSize, BOOL fLeaving)
{
	INVENTORY *pInventory;
	SAVECORPSE tCorpse;
	UNIT *hCorpse;
	void *ptNode;
	WORD wCount;
	int nResult;

	hCorpse = NULL;
	wCount = 0;
	pInventory = hUnit->ptInventory;
	ptNode = INVENTORYGetTrackedListHead(pInventory);
	if (ptNode)
	{
		hCorpse = SUnitFind(ptGame, UNIT_PLAYER, (DWORD)((UNIT *)INVENTORYNodeGetTrackedKey(ptNode)));
		if (hCorpse)
			wCount = 1;
	}
	*(WORD *)pbBuffer = SAVE_TAG_ITEMS;
	pbBuffer += 2;
	*(WORD *)pbBuffer = wCount;
	pbBuffer += 2;
	nResult = 4;
	nSize -= nResult;
	if (hCorpse)
	{
		tCorpse.nX = (int)UnitGetX(hCorpse);
		tCorpse.nY = (int)UnitGetY(hCorpse);
		if ((DWORD)nSize < sizeof(tCorpse))
		{
#line 1218
			D2FATAL("Out of memory in save buffer.\n"); }
		nSize -= sizeof(tCorpse);
		*(SAVECORPSE *)pbBuffer = tCorpse;
		pbBuffer += sizeof(tCorpse);
		pInventory = hCorpse->ptInventory;
		nResult = PlrSavePackItems(ptGame, pInventory, pbBuffer, nSize, FALSE, fLeaving) + 4 + sizeof(tCorpse); }
	return nResult;
}

static DWORD sgdwSaveHashHeader_epx = SStrHash("Header", 0, 0), sgdwSaveHashQuests = SStrHash("Quests", 0, 0), sgdwSaveHashWaypoints_mzr = SStrHash("Waypoints", 0, 0), sgdwSaveHashIntros_d4fx = SStrHash("Intros", 0, 0), sgdwSaveHashStats = SStrHash("Stats", 0, 0), sgdwSaveHashSkills_gpov = SStrHash("Skills", 0, 0), sgdwSaveHashItems_zogc = SStrHash("Items", 0, 0), sgdwSaveHashBodies = SStrHash("Bodies", 0, 0), sgdwSaveHashHireables = SStrHash("Hireables", 0, 0), sgdwSaveHashGameTime_wbzj = SStrHash("Game Time", 0, 0);

static int PlrSaveWritePetItems(GAME *ptGame, UNIT *hUnit, BYTE *pbBuffer, int nSize, DWORD fTrade, BOOL fLeaving)
{
	INVENTORY *pInventory;
	if (fTrade)
		return 0;
	pInventory = hUnit->ptInventory;
	return PlrSavePackItems(ptGame, pInventory, pbBuffer, nSize, fTrade, fLeaving);
}

static int PlrSaveWriteHireling(GAME *ptGame, UNIT *hUnit, BYTE *pbBuffer, int nMaxLength, BOOL fLeaving)
{
	THIREABLESAVEEX tHire;
	PETDATA *ptRecord;
	HIRELINGTXT *ptMercStats;
	UNIT *hPet;
	BYTE *pbItems;

	hPet = PlayerPetsFind(ptGame, hUnit, 7, TRUE);
	if (!hPet)
	{
		*pbBuffer = 0;
		return 1;
	}
#line 1254
	D2ASSERT(nMaxLength >= sizeof(THIREABLESAVEEX));
	tHire.wTag = SAVE_TAG_ITEMS;
	ptRecord = PlayerPetsGetData(hUnit, hPet->dwId);
	tHire.dwSeed = ptRecord->dwSeed;
	tHire.wName = (WORD)ptRecord->dwHireId;
	tHire.wHireId = (WORD)ptRecord->dwField08New;
	tHire.dwExperience = StatsUnitGetValue(hPet, 13);
	tHire.dwFlags = 0;
	ptMercStats = (HIRELINGTXT *)MonsterTblsGetHireling(tHire.wHireId, StatsUnitGetValue(hPet, 12));
	if (!ptMercStats)
	{
		*pbBuffer = 0;
		return 1;
	}
	tHire.wName -= ptMercStats->wNameFirst;
	if (SUnitIsDead(hPet))
		tHire.dwFlags = 65536;
	*(THIREABLESAVEEX *)pbBuffer = tHire;
	pbItems = pbBuffer + sizeof(THIREABLESAVEEX);
	nMaxLength -= sizeof(THIREABLESAVEEX);
	return pbItems + PlrSaveWritePetItems(ptGame, hPet, pbItems, nMaxLength, FALSE, fLeaving) - pbBuffer;
}

static int PlrSaveWriteHotkeys(UNIT *hUnit, BYTE *pbBuffer)
{
	SAVEHOTKEYS *ptKeys;
	SAVEHOTKEY *ptKey;
	CLIENT *ptClient;
	int nSkillId;
	DWORD dwHand, dwItemId;
	DWORD dwLeft, dwRight;
	int nLeftItem, nRightItem;
	BYTE *pbCur;
	int i;

	ptClient = SUnitGetClient(hUnit);
	if (!ptClient)
		return 0;
	ptKeys = (SAVEHOTKEYS *)pbBuffer;
	for (i = 8, ptKey = ptKeys->atKeys; i < 16; i++, ptKey++)
	{
		ClientGetPair(ptClient, i, &nSkillId, &dwHand, &dwItemId);
		if (nSkillId >= 221)
			nSkillId -= 65;
		if (dwItemId != -1)
		{
			ptKey->bSkill = 255;
			ptKey->bHand = 0;
		}
		else
		{
			ptKey->bSkill = (BYTE)nSkillId;
			ptKey->bHand = (BYTE)dwHand;
		}
	}
	UnitGetPlayerSwapLeftSkill(hUnit, &dwLeft, &nLeftItem);
	UnitGetPlayerSwapRightSkill(hUnit, &dwRight, &nRightItem);
	if (nLeftItem != -1)
		dwLeft = 0;
	if (nRightItem != -1)
		dwRight = 0;
	ptKeys->dwSwapLeft = dwLeft;
	pbCur = (BYTE *)&ptKeys->dwSwapRight;
	*(DWORD *)pbCur = dwRight;
	pbCur += sizeof(DWORD);
	return pbCur - pbBuffer;
}

int __fastcall PlrSaveWriteCharacter(GAME *ptGame, UNIT *hUnit, const char *pszName, BYTE *pbBuffer, int nSize, BOOL fTrade, BOOL fLeaving)
{
	int nLength, nTotal;
	BYTE *pbCur;

	nLength = PlrSaveWriteHeader(ptGame, hUnit, pszName, pbBuffer, nSize);
	if (nLength < 0)
		return 0;
	nSize -= nLength;
	pbCur = pbBuffer + nLength;
	nTotal = nLength;
	nLength = PlrSaveWriteQuests(hUnit, pbCur, nSize);
	nSize -= nLength;
	pbCur += nLength;
	nTotal += nLength;
	nLength = PlrSaveWriteWaypoints(hUnit, pbCur, nSize);
	if (nLength < 0)
		return 0;
	nSize -= nLength;
	pbCur += nLength;
	nTotal += nLength;
	nLength = PlrSaveWriteIntro(hUnit, pbCur, nSize);
	if (nLength < 0)
		return 0;
	nSize -= nLength;
	pbCur += nLength;
	nTotal += nLength;
	nLength = PlrSaveWriteStats(hUnit, pbCur, nSize);
	if (nLength < 0)
		return 0;
	nSize -= nLength;
	pbCur += nLength;
	nTotal += nLength;
	nLength = PlrSaveWriteSkills(hUnit, pbCur, nSize);
	if (nLength < 0)
		return 0;
	nSize -= nLength;
	pbCur += nLength;
	nTotal += nLength;
	nLength = PlrSaveWriteItems(ptGame, hUnit, pbCur, nSize, fTrade, fLeaving);
	if (nLength < 0)
		return 0;
	nSize -= nLength;
	pbCur += nLength;
	nTotal += nLength;
	nLength = PlrSaveWriteCorpses(ptGame, hUnit, pbCur, nSize, fLeaving);
	if (nLength < 0)
		return 0;
	nSize -= nLength;
	pbCur += nLength;
	nTotal += nLength;
	nLength = PlrSaveWriteHireling(ptGame, hUnit, pbCur, nSize, fLeaving);
	if (nLength < 0)
		return 0;
	nSize -= nLength;
	pbCur += nLength;
	nTotal += nLength;
	nLength = PlrSaveWriteHotkeys(hUnit, pbCur);
	if (nLength < 0)
		return 0;
	return nTotal + nLength;
}

static int sgnPlrSaveUnchanged = 0;
static int sgnPlrSaveWritten = 0;

BOOL __fastcall PlrSaveToDatabase(GAME *ptGame, UNIT *hUnit, const char *pszName, const char *pszAccount, BOOL fTrade, DWORD dwTokenResult, BOOL fLeaving)
{
	BYTE abBuffer[SAVE_BUFFER_SIZE];
	int nLength;
	CLIENT *ptClient;
	DWORD dwOldChecksum;
	DWORD dwChecksum;
	BOOL fSame;
	DWORD dwPermille;
	BYTE *pbData;
	int nUsed;
	int i;

	if (!gdwPlrSaveEnabled)
		return FALSE;
	nLength = PlrSaveWriteCharacter(ptGame, hUnit, pszName, abBuffer + 2, SAVE_BUFFER_SIZE, fTrade, fLeaving);
	if (nLength <= 0)
	{
#line 1755
		D2FATAL("Unable to save player to stream.\n");
	}
	nLength += 2;
	*(WORD *)abBuffer = (WORD)nLength;
	ptClient = SUnitGetClient(hUnit);
	dwOldChecksum = ClientGetChecksum(ptClient);
	dwChecksum = CRCCompute(abBuffer + 2, nLength - 2);
	fSame = dwChecksum == dwOldChecksum;
	if (fSame)
	{
		pbData = ClientGetBuffer(ptClient);
		nUsed = ClientGetBufferUsed(ptClient);
#line 1787
		D2ASSERT(pbData != NULL);
		if (nUsed != nLength - 2)
			fSame = FALSE;
		else
		{
			for (i = 0; i < nUsed; i++)
			{
				if (pbData[i] != abBuffer[i + 2])
				{
					fSame = FALSE;
					break;
				}
			}
		}
		if (!fSame)
			GameLog(6, "[SAVE]       *** '%s' len=%d: checksums matched but data didn't ***", pszName, nLength - 2);
		else
		{
			sgnPlrSaveUnchanged++;
			if (ptEventCallbackTable && ptEventCallbackTable->fpRelockDatabaseCharacter)
				((void (__fastcall *)(DWORD *, const char *))ptEventCallbackTable->fpRelockDatabaseCharacter)(&ptGame->dwDatabase, pszName);
			GameLog(6, "[SAVE]       '%s' did not change but was re-locked", pszName);
			return FALSE;
		}
	}
	sgnPlrSaveWritten++;
	dwPermille = sgnPlrSaveWritten * 1000 / (sgnPlrSaveUnchanged + sgnPlrSaveWritten);
	GameLog(6, "[SAVE]       '%s' len=%d cksum:%08X->%08X (%d.%d%%)", pszName, nLength - 2, dwOldChecksum, dwChecksum, dwPermille / 10, dwPermille % 10);
	ClientSetChecksum(ptClient, dwChecksum);
	if (ptEventCallbackTable)
	{
		if (ptEventCallbackTable->fpSaveDatabaseCharacter)
		{
#line 1843
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpSaveDatabaseCharacter), "ptEventCallbackTable->fpSaveDatabaseCharacter");
			((PFNSAVEDATABASECHARACTER)ptEventCallbackTable->fpSaveDatabaseCharacter)(&ptGame->dwDatabase, pszName, pszAccount, abBuffer, nLength, dwTokenResult);
			ClientSetBuffer(ptClient, abBuffer + 2, nLength - 2);
		}
	}
	return TRUE;
}

#line 1860
extern void __fastcall PlrSaveToFile(GAME *ptGame, UNIT *hUnit, const char *pszName, BYTE *pbBuffer, BOOL fTrade);
__inline void __fastcall PlrSaveToFile(GAME *ptGame, UNIT *hUnit, const char *pszName, BYTE *pbBuffer, BOOL fTrade)
{
	char szFile[500];
	char szPath[1024];
	FILE *pFile;
	int nLength;

	if (!gdwPlrSaveEnabled)
		return;
	SafesockGetSavePath(szPath, sizeof(szPath));
	sprintf(szFile, "%s%s.d2s", szPath, pszName);
	nLength = PlrSaveWriteCharacter(ptGame, hUnit, pszName, pbBuffer, SAVE_BUFFER_SIZE, fTrade, FALSE);
	if (nLength <= 0)
		return;
	pFile = fopen(szFile, "wb");
	if (pFile)
	{
		fwrite(pbBuffer, nLength, 1, pFile);
		fclose(pFile);
		return;
	}
	ErrorManagerLog("Unable to open player save file %s", szFile);
}

BOOL __fastcall PlrSaveCharacter(GAME *ptGame, UNIT *hUnit, const char *pszName, BOOL fLeaving)
{
	char szAccount[16];
	BYTE abBuffer[SAVE_BUFFER_SIZE];
	CLIENT *ptClient;
	DWORD dwType, dwId, dwTokenResult;
	BOOL fTrade;
	int nLength;
	BOOL bResult;

	if (!hUnit)
		return FALSE;
	hUnit->dwFlags &= ~2;
	if (StatsGetState(hUnit, 7))
		ErrorManagerLog("[SAVE ERROR] Tried to save a dead body!\n");
	fTrade = FALSE;
	dwType = 6;
	if (SUnitGetInteract(hUnit, &dwType, &dwId) && dwType == UNIT_PLAYER)
		fTrade = TRUE;
	ptClient = SUnitGetClient(hUnit);
	ClientGetAccount(ptClient, szAccount);
	ClientGetTokenResult(ptClient, &dwTokenResult);
	bResult = TRUE;
	if (ptGame->bGameType != 1 && ptGame->bGameType != 2)
	{
		if (ptEventCallbackTable)
			bResult = PlrSaveToDatabase(ptGame, hUnit, pszName, szAccount, fTrade, dwTokenResult, fLeaving);
		else
			PlrSaveToFile(ptGame, hUnit, pszName, abBuffer, fTrade);
	}
	else
	{
		if (ClientGetBuffer(ptClient))
			ClientFreeBuffer(ptClient);
		nLength = PlrSaveWriteCharacter(ptGame, hUnit, pszName, abBuffer, SAVE_BUFFER_SIZE, fTrade, FALSE);
#line 1909
		D2ASSERT(nLength > 0);
		DWORD dwClientId = ClientGetId(ptClient);
		ClientsAppendData(dwClientId, abBuffer, nLength, nLength, FALSE);
		ClientSetDataSending(ptClient);
	}
	return bResult;
}

static void __fastcall PlrSaveAttachUnit(GAME *ptGame, UNIT *hUnit, CLIENT *ptClient)
{
	PLRINFO *ptPlrInfo;

	ClientSetPlayerUnit(ptClient, hUnit);
	SUnitSetClient(hUnit, ptClient);
	UnitSetPlayerName(hUnit, ClientGetName(ptClient));
	SUnitInitSeed(hUnit, (D2SEED *)&ptGame->ptAct[NUM_ACTS]);
	UnitSetMode(hUnit, 1);
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	ptPlrInfo->hTrade = NULL;
	ptPlrInfo->dwTradeState = 0;
	ptPlrInfo->dwTradeEndTick = 0;
	ptPlrInfo->dwTradeMsgTick = 0;
}

static __inline BOOL PlrSaveIsExpansion(WORD wExpansion)
{
	return wExpansion != 0;
}

int __fastcall PlrSaveReadHeader(GAME *ptGame, CLIENT *ptClient, const BYTE *pbData, UNIT **phUnit, BOOL *pfNew, DWORD *pdwVersion, DWORD *pdwField1e, DWORD *pdwField1c, DWORD *pdwLeftSkillId, DWORD *pdwRightSkillId, int *pnRead)
{
	SAVEHEADER tSaveHeader;
	char szGuildName[28];
	char szGuildTag[4];
	UNIT *hUnit;
	DWORD dwLevel;
	BYTE bAct, bDifficulty;
	int i, nClass;
	char *pszName;
	DWORD dwFlags;
	DWORD dwExpansion;
	int nSkill;

	*pnRead = 0;
	memcpy(&tSaveHeader, pbData, sizeof(tSaveHeader));
	ClientSetFlags(ptClient, 0);
	if (tSaveHeader.dwMagic != SAVE_MAGIC)
	{
		if (!ptEventCallbackTable)
			goto lbOne;
		*pfNew = TRUE;
		return 0;
	}
	if (tSaveHeader.wSize != sizeof(tSaveHeader))
	{
		if (ptEventCallbackTable)
		{
			*pfNew = TRUE;
			return 0;
		}
		return 14;
	}
	*pdwVersion = tSaveHeader.dwVersion;
	switch (tSaveHeader.dwVersion)
	{
	case 71:
	case 72:
	case 73:
	case 80:
	case 81:
	case 82:
	case 83:
	case 84:
	case 85:
	case 86:
	case 87:
	case 88:
	case 89:
		break;
	default:
		if (ptEventCallbackTable)
		{
			*pfNew = TRUE;
			return 9;
		}
		goto lbOne;
	}
	tSaveHeader.szName[15] = 0;
	pszName = ClientGetName(ptClient);
	pszName[15] = 0;
	if (_stricmp(pszName, tSaveHeader.szName))
	{
		*pfNew = FALSE;
		goto lbOne;
	}
	dwExpansion = tSaveHeader.dwFlags & 32;
	dwFlags = tSaveHeader.dwFlags;
	if (PlrSaveIsExpansion(dwExpansion))
	{
		if (!ptGame->fExpansion)
		{
			ErrorManagerLog("[PLAYER LOAD]  Error Loading:%s  Error:SYSERROR_NOTEXPANSIONGAME\n", ClientGetName(ptClient));
			return 24;
		}
	}
	else if (ptGame->fExpansion)
	{
		ErrorManagerLog("[PLAYER LOAD]  Error Loading:%s  Error:SYSERROR_EXPANSIONGAME\n", ClientGetName(ptClient));
		return 23;
	}
	if (dwFlags & 4)
	{
		if (dwFlags & 8)
			return 21;
		if (!(ArenaGetFlags(ptGame) & 2048))
			return 20;
	}
	else if (ArenaGetFlags(ptGame) & 2048)
		return 19;
	dwLevel = (dwFlags >> 8) & 31;
	if ((int)dwLevel < 8 && ptGame->bDifficultyLevel > 1)
		return 18;
	if (PlrSaveIsExpansion(dwExpansion) && (int)dwLevel < 5 && ptGame->bDifficultyLevel > 0)
		return 17;
	if ((int)dwLevel < 4 && ptGame->bDifficultyLevel > 0)
		return 17;
	ClientSetGuildField(ptClient, tSaveHeader.wGuildFlags);
	memcpy(szGuildTag, &tSaveHeader.dwGuildTag, sizeof(szGuildTag));
	memcpy(szGuildName, tSaveHeader.szGuildName, sizeof(szGuildName));
	szGuildTag[3] = 0;
	szGuildName[sizeof(szGuildName) - 1] = 0;
	ClientSetGuildTag(ptClient, (const DWORD *)szGuildTag);
	ClientSetGuildName(ptClient, szGuildName);
	ClientSetGuildEmblem(ptClient, tSaveHeader.abGuildEmblem[0], tSaveHeader.abGuildEmblem[1], tSaveHeader.abGuildEmblem[2]);
	if (tSaveHeader.dwFlags & 1)
	{
		*pfNew = TRUE;
		tSaveHeader.dwFlags &= ~1;
		ClientSetFlags(ptClient, tSaveHeader.dwFlags);
		return 0;
	}
	ClientsSetWeaponSwitch(ptClient, (BYTE)(tSaveHeader.dwFlags >> 16) & 1);
	*pfNew = FALSE;
	nClass = tSaveHeader.wClass;
	ClientSetClass(ptClient, nClass);
	ClientSetFlags(ptClient, dwFlags);
	bAct = tSaveHeader.bAct & 15;
	bDifficulty = tSaveHeader.bAct >> 4;
	if (bAct >= NUM_ACTS || bDifficulty >= 3)
		goto lbNine;
	if (ptGame->bGameType == 3 && !ptGame->dwSeedFixed && ptGame->bDifficultyLevel == bDifficulty)
		ptGame->dwSeed = tSaveHeader.dwSeed;
	if (ptGame->bDifficultyLevel == bDifficulty)
		ClientSetAct(ptClient, bAct);
	else
		ClientSetAct(ptClient, 0);
	hUnit = SUnitCreate(UNIT_PLAYER, nClass, 0, 0, ptGame, NULL, 0, 0, 0);
	*phUnit = hUnit;
	PlrSaveAttachUnit(ptGame, hUnit, ptClient);
	SUnitMsgSendUnit(ClientGetGame(ptClient), *phUnit, ptClient);
	*pdwField1e = 16;
	*pdwField1c = 319;
	if (tSaveHeader.wField1e > 16 || tSaveHeader.wField1c > 319)
	{
		if (ptEventCallbackTable)
		{
			*pfNew = TRUE;
			return 0;
		}
		goto lbOne;
	}
	if (tSaveHeader.wField1e != 16)
		*pdwField1e = tSaveHeader.wField1e;
	if (tSaveHeader.wField1c != 319)
		*pdwField1c = tSaveHeader.wField1c;
	for (i = 0; i < 8; i++)
	{
		nSkill = tSaveHeader.abHotkeys[i][0];
		if (nSkill >= 156 && nSkill < 217)
			nSkill += 65;
		else if (nSkill == 255)
			nSkill = -1;
		ClientSetPair(ptClient, i, nSkill, tSaveHeader.abHotkeys[i][1], -1);
	}
	nSkill = tSaveHeader.bLeftSkillId;
	if (nSkill >= 156 && nSkill < 217)
		nSkill += 65;
	else if (nSkill == 255)
		nSkill = -1;
	*pdwLeftSkillId = nSkill;
	nSkill = tSaveHeader.bRightSkillId;
	if (nSkill >= 156 && nSkill < 217)
		nSkill += 65;
	else if (nSkill == 255)
		nSkill = -1;
	*pdwRightSkillId = nSkill;
	*pnRead = tSaveHeader.wSize;
	return 0;
lbOne:
	return 1;
lbNine:
	return 9;
}

extern int __fastcall PlrSaveReadQuests(UNIT *hUnit, BYTE *pbData, int *pnRead);
__inline int __fastcall PlrSaveReadQuests(UNIT *hUnit, BYTE *pbData, int *pnRead)
{
	SAVEQUESTS tQuests;
	SAVEQUESTS *ptQuests;
	PLRINFO *ptPlrInfo;
	int i;

	*pnRead = 0;
	memcpy(&tQuests, pbData, sizeof(tQuests));
	ptQuests = &tQuests;
	if (ptQuests->dwTag != 560951127 || ptQuests->dwField04 != 6)
		return 2;
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	for (i = 0; i < 3; i++)
		QuestRecordCopyAndSweep(ptPlrInfo->apQuestRecords[i], ptQuests->abQuests[i], 96, 1);
	*pnRead = sizeof(tQuests);
	return 0;
}

extern int __fastcall PlrSaveReadWaypoints(UNIT *hUnit, BYTE *pbData, int *pnRead);
__inline int __fastcall PlrSaveReadWaypoints(UNIT *hUnit, BYTE *pbData, int *pnRead)
{
	SAVEWAYPOINTS tWaypoints;
	SAVEWAYPOINTS *ptWaypoints;
	PLRINFO *ptPlrInfo;
	int i;

	*pnRead = 0;
	memcpy(&tWaypoints, pbData, sizeof(tWaypoints));
	ptWaypoints = &tWaypoints;
	if (ptWaypoints->wTag != 21335)
		return 3;
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	for (i = 0; i < 3; i++)
		WaypointCopyAndResetHistory(ptPlrInfo->apwWaypoints[i], (WORD *)ptWaypoints->abWaypoints[i]);
	*pnRead = sizeof(tWaypoints);
	return 0;
}

int __fastcall PlrSaveReadStats(GAME *ptGame, UNIT *hUnit, const BYTE *pbData, int nStats, DWORD dwVersion, int *pnRead)
{
	const int *pnValue;
	int nCount, i;

	*pnRead = 0;
	if (*(const WORD *)pbData != 26215)
		return 4;
	pbData += 2;
	pnValue = (const int *)(pbData + 3);
	nCount = 0;
	for (i = 0; i < nStats; i++)
	{
		if (pbData[i / 8] & (1 << (i & 7)))
		{
			nCount++;
			StatsUnitSetValue(hUnit, i, *pnValue++);
		}
		else
			StatsUnitSetValue(hUnit, i, 0);
	}
	nCount = nCount * 4 + 5;
	if (ArenaTestNoActChange(ptGame))
	{
		StatsUnitSetValue(hUnit, 6, StatsUnitCalcMaxHp(hUnit));
		StatsUnitSetValue(hUnit, 8, StatsUnitCalcMaxMana(hUnit));
	}
	StatsUnitSetValue(hUnit, 10, StatsUnitCalcMaxStamina(hUnit));
	*pnRead = nCount;
	return 0;
}

__inline void __fastcall PlrSaveAddSkill(GAME *ptGame, CLIENT *ptClient, UNIT *hUnit, int nSkill, BYTE bLevel)
{
	if (!bLevel)
		return;
	SkillsSetLevel(hUnit, nSkill, bLevel, 1);
}

int __fastcall PlrSaveReadSkills(GAME *ptGame, CLIENT *ptClient, UNIT *hUnit, const BYTE *pbData, DWORD dwUnused, DWORD dwVersion, int *pnRead)
{
	int nClass, nSkill, nRead, i;
	BYTE bLevel;
	const BYTE *pbLevel;

	*pnRead = 0;
	if (*(const WORD *)pbData != 26217)
		return 5;
	nClass = (int)ClientGetClass(ptClient);
	pbLevel = pbData + 2;
	i = 0;
	for (nSkill = sganSkillFirst[nClass]; nSkill < sganSkillFirst[nClass] + sganSkillCount[nClass]; nSkill++)
	{
		bLevel = pbLevel[i++];
		if (bLevel)
			SkillsSetLevel(hUnit, nSkill, bLevel, 1);
	}
	SCmdSendSkillList(ptClient, hUnit);
	nRead = sganSkillCount[nClass] + 2;
	SkillsRefreshUnit(hUnit);
	*pnRead = nRead;
	return 0;
}

int __fastcall PlrSaveUnpackItem(ITEMSAVE *ptItemSave, BYTE *pbBuffer)
{
	BITBUFFER tBuffer;
	DWORD i;
	int nOldId;
	GAMEITEMSTXT *ptStats;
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
	if (nOldId >= 0)
	{
		ptItemSave->nId = ItemTblsGetItemIndex(nOldId);
		ptStats = (GAMEITEMSTXT *)ItemTblsGetItemStats(ptItemSave->nId);
		if (ptStats)
		{
			ptItemSave->dwItemCode = ptStats->code;
			return ITEMSAVE_PACKED;
		}
	}
	ptItemSave->nId = (DWORD)-1;
	ptItemSave->dwItemCode = 0;
	return ITEMSAVE_PACKED;
}

int __fastcall PlrSaveReadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached);
int __fastcall PlrSaveNewCharacter(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4);

struct SAVEDITEM
{
 	DWORD		dwItemCode;
 	int			nModClass;
 	int			nLevelId;
 	DWORD		dwInitSeed;
 	DWORD		dwItemSeed;
};

int __fastcall PlrSaveReadItemRecords(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead)
{
	SAVEDITEM atSeen[1024];
	ITEMSAVE tItemSave;
	UNIT *hParent;
	DWORD dwItem;
	WORD wCount;
	int nAttached, nInnerAttached, nInnerAttached2, nRead, nResult, nSeen, i, j;
	int nItemSize;

	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 14;
	pbData += 2;
	wCount = *(WORD *)pbData;
	pbData += 2;
	nRead = 4;
	nSize -= 4;
	nSeen = 0;
	for (dwItem = 0; dwItem < (DWORD)wCount; dwItem++)
	{
		memset(&tItemSave, 0, sizeof(tItemSave));
		if (*(WORD *)pbData != SAVE_TAG_ITEMS)
			return 14;
		pbData += 2;
		nItemSize = PlrSaveUnpackItem(&tItemSave, pbData);
		pbData += nItemSize;
		nSize -= nItemSize + 2;
		nRead += nItemSize + 2;
		for (j = 0; j < nSeen; j++)
		{
			if (tItemSave.dwItemCode == atSeen[j].dwItemCode && tItemSave.nModClass == atSeen[j].nModClass && tItemSave.nLevelId == atSeen[j].nLevelId && tItemSave.dwInitSeed == atSeen[j].dwInitSeed && tItemSave.dwItemSeed == atSeen[j].dwItemSeed)
				goto seen;
			atSeen[nSeen].dwItemCode = tItemSave.dwItemCode;
			atSeen[nSeen].nModClass = tItemSave.nModClass;
			atSeen[nSeen].nLevelId = tItemSave.nLevelId;
			atSeen[nSeen].dwInitSeed = tItemSave.dwInitSeed;
			atSeen[nSeen].dwItemSeed = tItemSave.dwItemSeed;
			nSeen++;
		}
		nAttached = 0;
		hParent = NULL;
		if (fCorpse)
		{
			nResult = PlrSaveReadItem(ptGame, hUnit, &tItemSave, &hParent, &nAttached);
			if (nResult)
				return nResult;
		}
		else
		{
			nResult = PlrMsgLoadItem(ptGame, hUnit, &tItemSave, &hParent, &nAttached);
			if (nResult)
				continue;
		}
		for (i = 0; i < nAttached; i++)
		{
			memset(&tItemSave, 0, sizeof(tItemSave));
			if (*(WORD *)pbData != SAVE_TAG_ITEMS)
				return 14;
			pbData += 2;
			nItemSize = PlrSaveUnpackItem(&tItemSave, pbData);
			pbData += nItemSize;
			nSize -= nItemSize + 2;
			nRead += nItemSize + 2;
			if (fCorpse)
			{
				nResult = PlrSaveReadItem(ptGame, hUnit, &tItemSave, &hParent, &nInnerAttached);
				if (nResult)
					return nResult;
			}
			else
			{
				nResult = PlrMsgLoadItem(ptGame, hUnit, &tItemSave, &hParent, &nInnerAttached2);
				if (nResult)
					return nResult;
			}
		}
		continue;
seen:
		for (i = 0; i < tItemSave.bNumItemsAttached; i++)
		{
			memset(&tItemSave, 0, sizeof(tItemSave));
			if (*(WORD *)pbData != SAVE_TAG_ITEMS)
				return 14;
			pbData += 2;
			nItemSize = PlrSaveUnpackItem(&tItemSave, pbData);
			pbData += nItemSize;
			nSize -= nItemSize + 2;
			nRead += nItemSize + 2;
		}
	}
	*pnRead = nRead;
	return 0;
}

static __inline BOOL PlrSaveEquipCorpseItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem)
{
	INVENTORY *ptInventory;
	int nLoc;
	int nPage;

	ptInventory = hUnit->ptInventory;
	nLoc = ITEMSGetCategory(hItem);
	if (!nLoc)
		return FALSE;
	if (!INVENTORYSetLocSlot(ptInventory, hItem, nLoc))
		return FALSE;
	nPage = 3;
	if (nLoc == 11 || nLoc == 12)
		nPage = 4;
	if (!INVENTORYAddItem(ptInventory, hItem, nPage))
		return FALSE;
	ITEMSSetCategory(hItem, nLoc);
	hItem->dwFlags0 &= ~2;
	UnitSetMode(hItem, 1);
	ITEMSDataSetPage(hItem, 255);
	ITEMSDataSetCmdFlags(hItem, 8, 1);
	hItem->dwFlags0 &= ~33554432;
	INVENTORYAddDeltaNode(ptInventory, hItem);
	UnitSetChanged(hUnit, 1);
	QuestsItemAcquired(ptGame, hUnit, hItem);
	return TRUE;
}

int __fastcall PlrSaveReadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached)
{
	UNIT *hItem;
	DWORD dwX, dwY;

	hItem = PlrSaveRecreateItem(ptGame, ptItemSave);
	if (!hItem)
		return 13;
	switch (hItem->dwMode)
	{
	case IMODE_STORED:
		UnitSetMode(hItem, 4);
		dwX = ptItemSave->dwX;
		dwY = ptItemSave->dwY;
		UnitSetX(hItem, dwX);
		UnitSetY(hItem, dwY);
		if (!ITEMSModePlaceCursorItem(ptGame, hUnit, hItem->dwId, (int)UnitGetX(hItem), (int)UnitGetY(hItem), FALSE, FALSE, NULL))
			return 13;
		break;
	case IMODE_EQUIP:
		if (!PlrSaveEquipCorpseItem(ptGame, hUnit, hItem))
			return 13;
		break;
	case IMODE_SOCKETED:
	{
		int nResult;

		if (!*phParent)
			return 13;
		UnitSetMode(hItem, 4);
		if (!ITEMSModeSocketGem(ptGame, hUnit, hItem->dwId, (*phParent)->dwId, &nResult, FALSE, TRUE, FALSE))
			return 13;
		break;
	}
	default:
		return 13;
	}
	if (ptItemSave->bNumItemsAttached > 0)
		*phParent = hItem;
	*pnAttached = ptItemSave->bNumItemsAttached;
	return 0;
}

int __fastcall PlrSaveLoadCorpseItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hParent);

int __fastcall PlrSaveReadItemBuffers(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead)
{
	ITEMBRIEF tBrief;
	BYTE *pbStart;
	UNIT *hItem;
	UNIT *hParent;
	UNIT *hSocketed;
	int nCount, nUsed, nSockets, nResult, nOffset, i, j;

	pbStart = pbData;
	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 14;
	pbData += 2;
	nCount = *(WORD *)pbData;
	pbData += 2;
	for (i = 0; i < nCount; i++)
	{
		nOffset = pbStart - pbData;
		ITEMSUnpackBrief(pbData, nSize + nOffset, TRUE, &tBrief);
		if (tBrief.dwClassId == -1)
			return 14;
		hItem = ITEMSCreateFromBuffer(ptGame, NULL, pbData, nSize + nOffset, TRUE, &tBrief, &nUsed, dwVersion);
		pbData += nUsed;
		A2Q3Nothing(ptGame, hItem);   /* FIT: names A2Q3Nothing, the right function is INVENTORYModeOnItemLoaded */
		if (fCorpse)
			nResult = PlrSaveLoadCorpseItem(ptGame, hUnit, hItem, NULL);
		else
			nResult = PlrSaveLoadItem(ptGame, hUnit, hItem, NULL);
		nSockets = tBrief.nSockets;
		hParent = nSockets ? hItem : NULL;
		if (nResult)
		{
			SUnitFree(ptGame, hItem);
			if (nSockets)
				hParent = NULL;
		}
		for (j = 0; j < nSockets; j++)
		{
			nOffset = pbStart - pbData;
			ITEMSUnpackBrief(pbData, nSize + nOffset, TRUE, &tBrief);
			hSocketed = ITEMSCreateFromBuffer(ptGame, NULL, pbData, nSize + nOffset, TRUE, &tBrief, &nUsed, dwVersion);
			pbData += nUsed;
			A2Q3Nothing(ptGame, hSocketed);   /* FIT: names A2Q3Nothing, the right function is INVENTORYModeOnItemLoaded */
			if (hParent)
			{
				if (fCorpse)
					PlrSaveLoadCorpseItem(ptGame, hUnit, hSocketed, hParent);
				else
					PlrSaveLoadItem(ptGame, hUnit, hSocketed, hParent);
			}
		}
	}
	if (pnRead)
		*pnRead = pbData - pbStart;
	return 0;
}

int __fastcall PlrSaveLoadCorpseItem(GAME *ptGame, UNIT *hUnit, UNIT *hItem, UNIT *hParent)
{
	int nResult;

	switch (hItem->dwMode)
	{
	case IMODE_STORED:
		UnitSetMode(hItem, 4);
		if (!ITEMSModePlaceCursorItem(ptGame, hUnit, hItem->dwId, (int)UnitGetX(hItem), (int)UnitGetY(hItem), FALSE, FALSE, NULL))
			return 13;
		break;
	case IMODE_EQUIP:
		if (!PlrSaveEquipCorpseItem(ptGame, hUnit, hItem))
			return 13;
		break;
	case IMODE_SOCKETED:
		if (!hParent)
			return 13;
		UnitSetMode(hItem, 4);
		if (!ITEMSModeSocketGem(ptGame, hUnit, hItem->dwId, hParent->dwId, &nResult, FALSE, TRUE, FALSE))
			return 13;
		break;
	default:
		return 13;
	}
	return 0;
}

int __fastcall PlrSaveReadItems(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead)
{
	int nResult;

	nResult = 1;
	if (dwVersion)
	{
		switch (dwVersion)
		{
		case 71:
			nResult = PlrSaveReadItemRecords(ptGame, hUnit, pbData, dwVersion, nSize, fCorpse, pnRead);
			break;
		case 72:
		case 73:
		case 80:
		case 81:
		case 82:
		case 83:
		case 84:
		case 85:
		case 86:
		case 87:
		case 88:
		case 89:
			nResult = PlrSaveReadItemBuffers(ptGame, hUnit, pbData, dwVersion, nSize, fCorpse, pnRead);
			break;
		default:
			return 1;
		}
	}
	return nResult;
}

static __inline int PlrSaveReadCorpse(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead)
{
	CLIENT *ptClient;
	UNIT *hCorpse;
	int nItemsRead, nResult;

	*pnRead = 0;
	pbData += 12;
	nSize -= 12;
	hCorpse = SUnitCreate(UNIT_PLAYER, hUnit->dwClassId, 0, 0, ptGame, NULL, 1, 17, 0);
	if (!hCorpse)
		return 8;
	hCorpse->dwFlags0 &= ~4;
	ptClient = SUnitGetClient(hUnit);
	SUnitSetClient(hCorpse, ptClient);
	UnitSetPlayerName(hCorpse, ClientGetName(ptClient));
	SUnitInitSeed(hCorpse, (D2SEED *)&ptGame->ptAct[NUM_ACTS]);
	StatsUnitSetActiveStateBit(hCorpse, 7, 1);
	hCorpse->dwFlags0 &= ~16;
	INVENTORYSetOwnerId(hCorpse->ptInventory, hUnit->dwId);
	nResult = PlrSaveReadItems(ptGame, hCorpse, pbData, dwVersion, nSize, TRUE, &nItemsRead);
	if (nResult)
		return nResult;
	nSize = nItemsRead + 12;
	INVENTORYAppendTrackedNode(hUnit->ptInventory, hCorpse->dwId, 0, 1);
	SCmdSendAllCorpse(ptGame, hUnit->dwId, hCorpse->dwId, 1);
	*pnRead = nSize;
	return 0;
}

int __fastcall PlrSaveReadCorpses(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead)
{
	DWORD dwCorpse;
	WORD wCount;
	int nRead, nLength, nResult;

	*pnRead = 0;
	if (dwVersion)
	{
		switch (dwVersion)
		{
		case 71:
		case 72:
		case 73:
		case 80:
		case 81:
		case 82:
		case 83:
		case 84:
		case 85:
		case 86:
		case 87:
		case 88:
		case 89:
			break;
		default:
			return 1;
		}
	}
	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 14;
	pbData += 2;
	wCount = *(WORD *)pbData;
	pbData += 2;
	nSize -= 4;
	nRead = 4;
	for (dwCorpse = 0; dwCorpse < (DWORD)wCount; dwCorpse++)
	{
		nResult = PlrSaveReadCorpse(ptGame, hUnit, pbData, dwVersion, nSize, &nLength);
		if (nResult)
			return nResult;
		pbData += nLength;
		nSize -= nLength;
		nRead += nLength;
	}
	*pnRead = nRead;
	return 0;
}

static __inline int PlrSaveReadIntro(UNIT *hUnit, BYTE *pbData, int *pnRead)
{
	SAVEINTRO tIntro;
	int i;

	*pnRead = 0;
	memcpy(&tIntro, pbData, sizeof(tIntro));
	if (tIntro.wTag != 30465)
		return 11;
	for (i = 0; i < 3; i++)
	{
		PlrIntroSetMetBits(((PLRINFO *)UnitGetPlrInfo(hUnit))->ptIntro[i], tIntro.adwBits0[i]);
		PlrIntroSetIntroducedBits(((PLRINFO *)UnitGetPlrInfo(hUnit))->ptIntro[i], tIntro.adwBits1[i]);
	}
	*pnRead = sizeof(tIntro);
	return 0;
}

static __inline int PlrSaveReadHireling(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nMaxLength, int *pnRead)
{
	THIREABLESAVEEX *ptHire;
	HIRELINGTXT *ptMercStats;
	PETDATA tData;
	UNIT *hPet;
	BYTE *pbItems;
	DWORD dwDead;
	DWORD dwExperience;
	int nLevel, nNext, nMaxLevel, nPlayerLevel, nItemsRead, nResult;
	DWORD dwSeed;
	WORD wHire;

	*pnRead = 0;
	if (dwVersion == 71)
	{
		if (*(WORD *)pbData != SAVE_TAG_ITEMS)
			return 14;
		dwSeed = *(DWORD *)(pbData + 2);
		if (dwSeed)
		{
			wHire = *(WORD *)(pbData + 6);
			if (wHire)
				SUnitNpcRestoreHire(ptGame, hUnit, wHire, dwSeed, 0, FALSE);
		}
		*pnRead = 8;
		return 0;
	}
	if ((DWORD)nMaxLength < 1)
	{
		ErrorManagerLog("Premature end of save data.");
		return 14;
	}
	if (!*pbData)
	{
		*pnRead = 1;
		return 0;
	}
	*pnRead = 0;
	if ((DWORD)nMaxLength < sizeof(THIREABLESAVEEX))
	{
		ErrorManagerLog("Premature end of save data.");
		return 14;
	}
	ptHire = (THIREABLESAVEEX *)pbData;
	pbItems = pbData + sizeof(THIREABLESAVEEX);
	dwDead = ptHire->dwFlags & 65536;
	ptMercStats = (HIRELINGTXT *)MonsterTblsGetHireling(ptHire->wHireId, 1);
	if (!ptMercStats)
	{
		ErrorManagerLog("Unable to load merc.");
		return 14;
	}
	ptHire->wName += ptMercStats->wNameFirst;
	if (ptHire->wName > ptMercStats->wNameLast)
		ptHire->wName = ptMercStats->wNameFirst;
	hPet = SUnitNpcRestoreHire(ptGame, hUnit, ptHire->wName, ptHire->dwSeed, ptMercStats->Class, dwDead);
	if (!hPet)
	{
		ErrorManagerLog("Unable to load merc.");
		return 14;
	}
	tData.dwSeed = ptHire->dwSeed;
	tData.dwHireId = ptHire->wName;
	tData.dwField08New = ptHire->wHireId;
	PlayerPetsSetData(hUnit, 7, hPet->dwId, &tData);
	nPlayerLevel = StatsUnitGetValue(hUnit, 12);
	nMaxLevel = DataTblsGetMaxLevel(0);
	nLevel = 1;
	dwExperience = ptHire->dwExperience;
	StatsUnitSetValue(hPet, 13, dwExperience);
	SUnitMsgUnitStat(hPet, 13, dwExperience);
	while (1)
	{
		ptMercStats = (HIRELINGTXT *)MonsterTblsGetHireling(ptHire->wHireId, nLevel);
#line 3569
		D2ASSERT(ptMercStats);
		nNext = nLevel + 1;
		if (nNext > nMaxLevel || dwExperience < (DWORD)MonsterKillsLogCalcExperience(nNext, ptMercStats->exp_lvl))
			break;
		nLevel = nNext;
	}
	MonsterAIHirelingLevelUp(ptGame, hUnit, hPet, nLevel);
	if (!hPet->ptInventory)
		hPet->ptInventory = (INVENTORY *)INVENTORYCreate(hPet->pMemPool, hPet->dwId, 1, hPet->dwClassId, 0);
	if (dwDead)
	{
		PlayerPetsRemoveUnit(ptGame, hUnit, hPet);
		hPet->dwFlags0 |= 65536;
		SUnitSetMode(ptGame, hPet, 12);
		MonsterRemoveEvents(ptGame, hPet);
	}
	nResult = PlrSaveReadItems(ptGame, hPet, pbItems, dwVersion, nMaxLength - (pbItems - pbData), FALSE, &nItemsRead);
	if (nResult)
		return nResult;
	pbItems += nItemsRead;
	ITEMSModeCheckEquipment(ptGame, hPet, FALSE, FALSE);
	ITEMSModeRefreshItems(ptGame, hPet, FALSE);
	MonsterAIHirelingSendStats(ptGame, hUnit, 1);
	*pnRead = pbItems - pbData;
	return 0;
}

int __fastcall PlrSaveReadCharacter(GAME *ptGame, CLIENT *ptClient, BYTE *pbData, int nSize, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	PLRINFO *ptPlrInfo;
	UNIT *hUnit;
	DWORD dwVersion, dwField1e, dwUnused, dwLeftSkillId, dwRightSkillId;
	BOOL fNew;
	int nRead, nResult, nLife, nMana;
	int nGold;
	int nLevel;
	int nLevelExp;
	BYTE *pbCur;

	hUnit = NULL;
	*phUnit = NULL;
	if ((DWORD)nSize < sizeof(SAVEHEADER))
		return 9;
	nResult = PlrSaveReadHeader(ptGame, ptClient, pbData, &hUnit, &fNew, &dwVersion, &dwField1e, &dwUnused, &dwLeftSkillId, &dwRightSkillId, &nRead);
	if (nResult)
		return nResult;
	if (fNew)
		return PlrSaveNewCharacter(ptGame, ptClient, phUnit, dwArg2, dwArg3, dwArg4);
	*phUnit = hUnit;
	nSize -= nRead;
	pbCur = pbData + nRead;
	nResult = PlrSaveReadQuests(hUnit, pbCur, &nRead);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadWaypoints(hUnit, pbCur, &nRead);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadIntro(hUnit, pbCur, &nRead);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadStats(ptGame, hUnit, pbCur, 16, dwVersion, &nRead);
	if (nResult)
		return nResult;
	nLife = StatsUnitGetValue(hUnit, 6);
	nMana = StatsUnitGetValue(hUnit, 8);
	nGold = StatsUnitGetValue(hUnit, 14);
	if (nGold < 0 || nGold > (int)UnitCalcGoldLimit(hUnit))
		UnitStatSet(hUnit, 14, 0);
	nGold = StatsUnitGetValue(hUnit, 15);
	if (nGold < 0 || nGold > (int)UnitCalcGoldBankLimit(hUnit))
		UnitStatSet(hUnit, 15, 0);
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadSkills(ptGame, ptClient, hUnit, pbCur, dwUnused, dwVersion, &nRead);
	if (nResult)
		return nResult;
	if (dwLeftSkillId)
		SkillsSetCurrent(hUnit, TRUE, (int)dwLeftSkillId, -1);
	if (dwRightSkillId)
		SkillsSetCurrent(hUnit, FALSE, (int)dwRightSkillId, -1);
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	ptPlrInfo->dwLeftSkillId = dwLeftSkillId;
	ptPlrInfo->dwRightSkillId = dwRightSkillId;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadItems(ptGame, hUnit, pbCur, dwVersion, nSize, FALSE, &nRead);
	if (!nResult)
	{
		nSize -= nRead;
		pbCur += nRead;
		nResult = PlrSaveReadCorpses(ptGame, hUnit, pbCur, dwVersion, nSize, &nRead);
		if (!nResult)
		{
			nSize -= nRead;
			pbCur += nRead;
			nResult = PlrSaveReadHireling(ptGame, hUnit, pbCur, dwVersion, nSize, &nRead);
			if (!nResult)
			{
				nSize -= nRead;
				pbCur += nRead;
				nRead = 0;
				PlrSaveReadHotkeys(ptGame, hUnit, pbCur, dwVersion, nSize, &nRead);
			}
		}
	}
	StatsUnitSetValue(hUnit, 6, nLife);
	StatsUnitSetValue(hUnit, 8, nMana);
	StatsUnitSetValue(hUnit, 68, 100);
	StatsUnitSetValue(hUnit, 67, 75);
	StatsUnitSetValue(hUnit, 69, 100);
	nLevel = StatsUnitGetBaseValue(hUnit, 12);
	nLevelExp = DataTblsGetExperience(hUnit->dwClassId, nLevel);
	StatsUnitSetValue(hUnit, 30, nLevelExp);
	if (ClientsGetWeaponSwitch(ptClient))
		SCmdSendWeaponSwitch(ptClient);
	return 0;
}

int __fastcall PlrSaveNewCharacter(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	PLRINFO *ptPlrInfo;
	UNIT *hUnit;
	BYTE bAct;

	ClientMarkNew(ptClient);
	DWORD dwClass = ClientGetClass(ptClient);
	hUnit = SUnitCreate(UNIT_PLAYER, (int)dwClass, 0, 0, ptGame, NULL, 0, 0, 0);
	PlrSaveAttachUnit(ptGame, hUnit, ptClient);
	SUnitMsgSendUnit(ptGame, hUnit, ptClient);
	bAct = ClientGetAct(ptClient);
	PlrEvalInit(ptGame, hUnit, bAct);
	PlayerAddStartItems(hUnit, ptGame, bAct);
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	ptPlrInfo->dwLeftSkillId = 0;
	ptPlrInfo->dwRightSkillId = 0;
	if (!bAct)
	{
		switch (hUnit->dwClassId)
		{
		case 1:
			SkillsSetCurrent(hUnit, FALSE, SKILL_SORCERESS_START, -1);
			ptPlrInfo->dwRightSkillId = 36;
			break;
		case 2:
			SkillsSetCurrent(hUnit, FALSE, SKILL_RAISESKELETON, -1);
			ptPlrInfo->dwRightSkillId = 70;
			break;
		}
	}
	QuestsPlayerStarted(ptGame, hUnit, TRUE);
	*phUnit = hUnit;
	return 0;
}

int __fastcall PlrSaveReadHotkeys(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead)
{
	SAVEHOTKEY *ptKey;
	CLIENT *ptClient;
	DWORD *pdwSwap;
	DWORD dwLeft, dwRight;
	int nSkill, i;

	*pnRead = 0;
	ptClient = SUnitGetClient(hUnit);
	if (!ptClient)
		return 0;
	*pnRead = 8 * sizeof(SAVEHOTKEY);
	if (dwVersion <= 72)
		return 0;
	ptKey = (SAVEHOTKEY *)pbData;
	for (i = 8; i < 16; i++, ptKey++)
	{
		nSkill = ptKey->bSkill;
		if (nSkill >= 156 && nSkill < 217)
			nSkill += 65;
		else if (nSkill == 255)
			nSkill = -1;
		ClientSetPair(ptClient, i, nSkill, ptKey->bHand, -1);
	}
	if (dwVersion > 81)
	{
		pdwSwap = (DWORD *)(pbData + *pnRead);
		dwLeft = pdwSwap[0];
		dwRight = pdwSwap[1];
		UnitSetPlayerSwapLeftSkill(hUnit, dwLeft, -1);
		UnitSetPlayerSwapRightSkill(hUnit, dwRight, -1);
		*pnRead += 8;
	}
	return 0;
}

int __fastcall PlrSaveLoadFile(GAME *ptGame, CLIENT *ptClient, const char *pszName, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	char szFile[500];
	char szPath[1024];
	BYTE abBuffer[SAVE_BUFFER_SIZE];
	UNIT *hUnit;
	FILE *pFile;
	DWORD dwRead;
	int nResult;

	nResult = 0;
	hUnit = NULL;
	*phUnit = NULL;
	SafesockGetSavePath(szPath, sizeof(szPath));
	sprintf(szFile, "%s%s.d2s", szPath, pszName);
	pFile = fopen(szFile, "rb");
	if (pFile)
	{
		dwRead = fread(abBuffer, 1, SAVE_BUFFER_SIZE, pFile);
		fclose(pFile);
		if (dwRead)
		{
			nResult = PlrSaveReadCharacter(ptGame, ptClient, abBuffer, (int)dwRead, &hUnit, dwArg2, dwArg3, dwArg4);
			if (nResult != 0)
				return nResult;
		}
	}
	*phUnit = hUnit;
	if (hUnit == NULL)
		nResult = 14;
	return nResult;
}

static void PlrSaveTemplateCharacter(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit)
{
	CHARTEMPLATETXT *ptTemplate;
	UNIT *hUnit;
	DWORD dwExperience, dwExperiencePrev;
	int nTemplate, i;

	nTemplate = ClientGetCharTemplate(ptClient);
	ptTemplate = (CHARTEMPLATETXT *)ArenaGetCharTemplate(nTemplate, ArenaGetType(ptGame));
	hUnit = SUnitCreate(UNIT_PLAYER, ptTemplate->nClassId, 0, 0, ptGame, NULL, 0, 0, 0);
	PlrSaveAttachUnit(ptGame, hUnit, ptClient);
	SUnitMsgSendUnit(ptGame, hUnit, ptClient);
	PlrEvalInit(ptGame, hUnit, 0);
	StatsUnitSetValue(hUnit, 0, ptTemplate->str);
	StatsUnitSetValue(hUnit, 1, ptTemplate->Int);
	StatsUnitSetValue(hUnit, 2, ptTemplate->dex);
	StatsUnitSetValue(hUnit, 3, ptTemplate->vit);
	dwExperience = DataTblsGetExperience(ptTemplate->nClassId, ptTemplate->level);
	dwExperiencePrev = DataTblsGetExperience(ptTemplate->nClassId, ptTemplate->level - 1);
	StatsUnitSetValue(hUnit, 30, dwExperience);
	StatsUnitSetValue(hUnit, 13, dwExperiencePrev);
	StatsUnitSetValue(hUnit, 12, ptTemplate->level);
	StatsUnitSetValue(hUnit, 9, ptTemplate->Mana << 8);
	StatsUnitSetValue(hUnit, 8, ptTemplate->Mana << 8);
	StatsUnitSetValue(hUnit, 7, ptTemplate->Hitpoints << 8);
	StatsUnitSetValue(hUnit, 6, ptTemplate->Hitpoints << 8);
	StatsUnitSetValue(hUnit, 27, ptTemplate->ManaRegenBonus);
	StatsUnitSetValue(hUnit, 67, ptTemplate->Velocity);
	StatsUnitSetValue(hUnit, 68, ptTemplate->AttackRate);
	StatsUnitSetValue(hUnit, 69, ptTemplate->OtherRate);
	for (i = 0; i < 9; i++)
	{
		if (ptTemplate->Skill[i] && ptTemplate->SkillLevel[i])
			PlrSaveAddSkill(ptGame, ptClient, hUnit, ptTemplate->Skill[i], (BYTE)ptTemplate->SkillLevel[i]);
	}
	if (ptTemplate->RightSkill)
		SkillsSetCurrent(hUnit, FALSE, ptTemplate->Skill[ptTemplate->RightSkill - 1], -1);
	for (i = 0; i < 15; i++)
		PlayerAddStartItem(ptGame, hUnit, &ptTemplate->tItem[i]);
	QuestsPlayerStarted(ptGame, hUnit, TRUE);
	*phUnit = hUnit;
}

static BOOL PlrSaveIsClientGame(GAME *ptGame)
{
	if (ptGame->bGameType == 1 || ptGame->bGameType == 2)
		return TRUE;
	return FALSE;
}

static int PlrSaveReadFromClient(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	BYTE *pbBuffer;
	int nUsed, nResult;

	*phUnit = NULL;
	pbBuffer = ClientGetBuffer(ptClient);
	nUsed = ClientGetBufferUsed(ptClient);
	if (!nUsed)
		return 14;
	nResult = PlrSaveReadCharacter(ptGame, ptClient, pbBuffer, nUsed, phUnit, dwArg2, dwArg3, dwArg4);
	if (nResult)
	{
		*phUnit = NULL;
		return nResult;
	}
	if (*phUnit)
	{
		if (PlrSaveIsClientGame(ptGame))
			ClientFreeBuffer(ptClient);
		QuestsPlayerStarted(ptGame, *phUnit, FALSE);
	}
	return 0;
}

extern int PlrSaveReadFromDisk(GAME *ptGame, CLIENT *ptClient, char *szName, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4);
__inline int PlrSaveReadFromDisk(GAME *ptGame, CLIENT *ptClient, char *szName, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	UNIT *hUnit;
	int nResult;

	hUnit = NULL;
	nResult = PlrSaveLoadFile(ptGame, ptClient, szName, &hUnit, dwArg2, dwArg3, dwArg4);
	if (hUnit)
		QuestsPlayerStarted(ptGame, hUnit, FALSE);
	*phUnit = hUnit;
	return nResult;
}

int __fastcall PlrSaveLoadCharacter(GAME *ptGame, CLIENT *ptClient, char *szName, DWORD dwArg, UNIT **phUnit, DWORD dwArg2, DWORD dwArg3, DWORD dwArg4)
{
	int nResult;

	nResult = 0;
	if (ArenaTestCharTemplate(ptGame))
	{
		PlrSaveTemplateCharacter(ptGame, ptClient, phUnit);
	}
	else
	{
		if (PlrSaveIsClientGame(ptGame) || ptEventCallbackTable)
		{
			nResult = PlrSaveReadFromClient(ptGame, ptClient, phUnit, dwArg2, dwArg3, dwArg4);
			if (nResult)
				return nResult;
		}
		else
		{
			if (dwArg)
				nResult = PlrSaveReadFromDisk(ptGame, ptClient, szName, phUnit, dwArg2, dwArg3, dwArg4);
			if (!*phUnit)
				nResult = PlrSaveNewCharacter(ptGame, ptClient, phUnit, dwArg2, dwArg3, dwArg4);
		}
#line 4441
		D2ASSERT(*phUnit);
	}
	SkillsRefreshUnit(*phUnit);
	return nResult;
}
