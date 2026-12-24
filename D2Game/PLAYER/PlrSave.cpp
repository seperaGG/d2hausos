#include <windows.h>
#include <stdio.h>
#include "../D2game.h"
#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Game\\PLAYER\\PlrSave.cpp"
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
#include "../UNIT/SUnit.h"
#include "../UNIT/SUnitMsg.h"
#include "../GUILDS/Guilds.h"
#include "../SKILLS/Skills.h"
#include "Fog.imports.h"
#include "UnitStat.h"

#define UNIT_PLAYER			0
#define DIABLO2_NUMACTS		4
#define SAVE_MAGIC			0xAA55AA55
#define SAVE_VERSION		71
#define SAVE_TAG_ITEMS		19786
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
void __fastcall ClientSetPair(CLIENT *ptClient, int nIndex, DWORD dwSkillId, DWORD dwHand);
void __fastcall ClientGetPair(CLIENT *ptClient, int nIndex, DWORD *pdw0, DWORD *pdw1);
void __fastcall ClientSetGuildField(CLIENT *ptClient, WORD wValue);
void __fastcall ClientSetGuildTag(CLIENT *ptClient, const DWORD *pdwValue);
void __fastcall ClientSetGuildName(CLIENT *ptClient, const char *pszValue);
void __fastcall ClientGetGuildEmblem(CLIENT *ptClient, BYTE *pb0, BYTE *pb1, BYTE *pb2);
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
UNIT * __fastcall PlrSaveRecreateItem(GAME *ptGame, CLIENT *ptClient, UNIT *hUnit, ITEMSAVE *ptItemSave);

DWORD gdwPlrSaveEnabled = 1;

static const int sganSkillFirst[5] = { 6, 36, 66, 96, 126 };
static const int sganSkillCount[5] = { 30, 30, 30, 30, 30 };

#line 164
int __fastcall PlrMsgLoadItem(GAME *ptGame, CLIENT *ptClient, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached)
{
	UNIT *hItem;

	if (pnAttached)
		*pnAttached = 0;
	hItem = PlrSaveRecreateItem(ptGame, ptClient, hUnit, ptItemSave);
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

		if (!*phParent)
			return 12;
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

extern UNIT *sghRecreateUnit;
extern CLIENT *sgptRecreateClient;

UNIT * __fastcall PlrSaveRecreateItem(GAME *ptGame, CLIENT *ptClient, UNIT *hUnit, ITEMSAVE *ptItemSave)
{
	ITEMCREATE tCreate;
	UNIT *hItem;
	int i;

	sghRecreateUnit = hUnit;
	sgptRecreateClient = ptClient;
	memset(&tCreate, 0, sizeof(tCreate));
	tCreate.wVersion = ptItemSave->wVersion;
	tCreate.nLevel = ptItemSave->nLevelId;
	tCreate.dwClassId = ptItemSave->nId;
	tCreate.dwMode = ptItemSave->bMode;
	tCreate.nX = ptItemSave->dwX;
	tCreate.nY = ptItemSave->dwY;
	tCreate.wCreateFlags = 1;
	tCreate.ptGame = ptGame;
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
	{
		sghRecreateUnit = NULL;
		sgptRecreateClient = NULL;
		return NULL;
	}
	ITEMSDataSetUniqueOrSetRow(hItem, ptItemSave->nModClass);
	ITEMSDataSetPage(hItem, ptItemSave->bPage);
	sghRecreateUnit = NULL;
	sgptRecreateClient = NULL;
	return hItem;
}

void __stdcall PlrSaveCharacterStd(GAME *ptGame, UNIT *hUnit, const char *pszName)
{
	PlrSaveCharacter(ptGame, hUnit, pszName);
}

#define UnitGetStats(hUnit)	((hUnit)->hStats)

int __fastcall PlrSaveWriteHeader(GAME *ptGame, UNIT *hPlayer, const char *pszName, BYTE *pbBuffer, int nSize)
{
	SAVEHEADER tSaveHeader;
	CLIENT *hClient;
	DWORD dwSkillId, dwHand;
	void *hSkill;
	int i;

	if ((DWORD)nSize < sizeof(tSaveHeader))
	{
#line 361
		D2FATAL("Out of memory in save buffer.\n");
	}
	hClient = SUnitGetClient(hPlayer);
	memset(&tSaveHeader, 0, sizeof(tSaveHeader));
	if (ArenaHasGuild(ptGame) && GuildsGetData(ptGame))
	{
		if ((int)GuildsGetRank(GuildsGetData(ptGame)) >= 1)
			GuildGetEmblem(GuildsGetData(ptGame), &tSaveHeader.abGuildEmblem[0], &tSaveHeader.abGuildEmblem[1], &tSaveHeader.abGuildEmblem[2]);
		ClientSetGuildEmblem(hClient, tSaveHeader.abGuildEmblem[0], tSaveHeader.abGuildEmblem[1], tSaveHeader.abGuildEmblem[2]);
	}
	else
		ClientGetGuildEmblem(hClient, &tSaveHeader.abGuildEmblem[0], &tSaveHeader.abGuildEmblem[1], &tSaveHeader.abGuildEmblem[2]);
#line 393
	D2ASSERT(UnitGetStats ( hPlayer ));
	tSaveHeader.dwMagic = SAVE_MAGIC;
	tSaveHeader.dwVersion = SAVE_VERSION;
	strcpy(tSaveHeader.szName, pszName);
	tSaveHeader.wField1c = 221;
	tSaveHeader.wField1e = 16;
	tSaveHeader.wClass = (WORD)ClientGetClass(hClient);
	tSaveHeader.wSize = sizeof(tSaveHeader);
	tSaveHeader.wLevel = (WORD)StatsUnitGetValue(hPlayer, 12);
	tSaveHeader.dwFlags = ClientGetFlags(hClient);
	if (ptGame->bGameType)
		tSaveHeader.dwSeed = ptGame->dwSeed;
	else
		tSaveHeader.dwSeed = 0;
	for (i = 0; i < 8; i++)
	{
		ClientGetPair(hClient, i, &dwSkillId, &dwHand);
		tSaveHeader.abHotkeys[i][0] = (BYTE)dwSkillId;
		tSaveHeader.abHotkeys[i][1] = (BYTE)dwHand;
	}
	hSkill = (void *)UnitGetLeftSkill(hPlayer);
	if (hSkill)
#line 421
		tSaveHeader.bLeftSkillId = (BYTE)SkillsGetNodeType(hSkill);
	hSkill = (void *)UnitGetRightSkill(hPlayer);
	if (hSkill)
		tSaveHeader.bRightSkillId = (BYTE)SkillsGetNodeType(hSkill);
	if (hClient)
	{
		tSaveHeader.bAct = ClientGetAct(hClient);
	}
#line 429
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
#line 475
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
#line 523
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
#line 570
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
#line 603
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
#line 711
		D2FATAL("Out of memory in save buffer.\n");
	}
	*(WORD *)pbBuffer = 26217;
	pbBuffer += 2;
	hClient = SUnitGetClient(hUnit);
#line 720
	D2ASSERT(hClient);
	nClass = (int)ClientGetClass(hClient);
	for (nSkill = sganSkillFirst[nClass]; nSkill < sganSkillFirst[nClass] + sganSkillCount[nClass]; nSkill++)
		*pbBuffer++ = (BYTE)SkillsCalcNodeLevel(hUnit, (SKILL *)SkillsFindByKey(hUnit, nSkill), 0);
	return sganSkillCount[nClass] + 2;
}

int __fastcall PlrSaveWriteItems(UNIT *hUnit, BYTE *pbBuffer, int nSize, BOOL fTrade)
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
	return ItemSavePackList(pInventory, pbBuffer, nSize, fTrade);
}

int __fastcall PlrSaveWriteCorpses(GAME *ptGame, UNIT *hUnit, BYTE *pbBuffer, int nSize)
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
#line 795
			D2FATAL("Out of memory in save buffer.\n"); }
		nSize -= sizeof(tCorpse);
		*(SAVECORPSE *)pbBuffer = tCorpse;
		pbBuffer += sizeof(tCorpse);
		pInventory = hCorpse->ptInventory;
		nResult = ItemSavePackList(pInventory, pbBuffer, nSize, 0) + 4 + sizeof(tCorpse); }
	return nResult;
}

static DWORD sgdwSaveHashHeader_epx = SStrHash("Header", 0, 0), sgdwSaveHashQuests = SStrHash("Quests", 0, 0), sgdwSaveHashWaypoints_mzr = SStrHash("Waypoints", 0, 0), sgdwSaveHashIntros_d4fx = SStrHash("Intros", 0, 0), sgdwSaveHashStats = SStrHash("Stats", 0, 0), sgdwSaveHashSkills_gpov = SStrHash("Skills", 0, 0), sgdwSaveHashItems_zogc = SStrHash("Items", 0, 0), sgdwSaveHashBodies = SStrHash("Bodies", 0, 0), sgdwSaveHashHireables = SStrHash("Hireables", 0, 0), sgdwSaveHashGameTime_wbzj = SStrHash("Game Time", 0, 0);

int __fastcall PlrSaveWriteCharacter(GAME *ptGame, UNIT *hUnit, const char *pszName, BYTE *pbBuffer, int nSize, BOOL fTrade)
{
	SAVEPET tPet;
	PETDATA *ptRecord;
	UNIT *hPet;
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
	nLength = PlrSaveWriteItems(hUnit, pbCur, nSize, fTrade);
	if (nLength < 0)
		return 0;
	nSize -= nLength;
	pbCur += nLength;
	nTotal += nLength;
	nLength = PlrSaveWriteCorpses(ptGame, hUnit, pbCur, nSize);
	if (nLength < 0)
		return 0;
	nTotal += nLength;
	hPet = PlayerPetsFind(ptGame, hUnit, 7, 0);
	tPet.wTag = SAVE_TAG_ITEMS;
	tPet.dwSeed = 0;
	tPet.wHireId = 0;
	if (hPet)
	{
		ptRecord = PlayerPetsGetData(hUnit, hPet->dwId);
		tPet.dwSeed = ptRecord->dwSeed;
		tPet.wHireId = (WORD)ptRecord->dwHireId;
	}
	*(SAVEPET *)(pbCur + nLength) = tPet;
	return nTotal + 8;
}

static int sgnPlrSaveUnchanged = 0;
static int sgnPlrSaveWritten = 0;

BOOL __fastcall PlrSaveToDatabase(GAME *ptGame, UNIT *hUnit, const char *pszName, const char *pszAccount, BOOL fTrade, DWORD dwTokenResult)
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
	nLength = PlrSaveWriteCharacter(ptGame, hUnit, pszName, abBuffer + 2, SAVE_BUFFER_SIZE, fTrade);
	if (nLength <= 0)
	{
#line 1146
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
#line 1178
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
#line 1234
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpSaveDatabaseCharacter), "ptEventCallbackTable->fpSaveDatabaseCharacter");
			((PFNSAVEDATABASECHARACTER)ptEventCallbackTable->fpSaveDatabaseCharacter)(&ptGame->dwDatabase, pszName, pszAccount, abBuffer, nLength, dwTokenResult);
			ClientSetBuffer(ptClient, abBuffer + 2, nLength - 2);
		}
	}
	return TRUE;
}

#line 1251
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
	nLength = PlrSaveWriteCharacter(ptGame, hUnit, pszName, pbBuffer, SAVE_BUFFER_SIZE, fTrade);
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

BOOL __fastcall PlrSaveCharacter(GAME *ptGame, UNIT *hUnit, const char *pszName)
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
	if (ArenaHasGuild(ptGame) && GuildsGetData(ptGame) && !GuildsGetEmblemChanged(GuildsGetData(ptGame)) && !(hUnit->dwFlags & 2))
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
			bResult = PlrSaveToDatabase(ptGame, hUnit, pszName, szAccount, fTrade, dwTokenResult);
		else
			PlrSaveToFile(ptGame, hUnit, pszName, abBuffer, fTrade);
	}
	else
	{
		if (ClientGetBuffer(ptClient))
			ClientFreeBuffer(ptClient);
		nLength = PlrSaveWriteCharacter(ptGame, hUnit, pszName, abBuffer, SAVE_BUFFER_SIZE, fTrade);
#line 1300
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

int __fastcall PlrSaveReadHeader(GAME *ptGame, CLIENT *ptClient, const BYTE *pbData, int nSize, UNIT **phUnit, BOOL *pfNew, DWORD *pdwVersion, DWORD *pdwField1e, DWORD *pdwField1c, DWORD *pdwLeftSkillId, DWORD *pdwRightSkillId, int *pnRead, int *pnErrorPos)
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

	*pnRead = 0;
	if ((DWORD)nSize < sizeof(tSaveHeader))
		return 9;
	memcpy(&tSaveHeader, pbData, sizeof(tSaveHeader));
	ClientSetFlags(ptClient, 0);
	if (tSaveHeader.dwMagic != SAVE_MAGIC)
		return 1;
	if (tSaveHeader.wSize != sizeof(tSaveHeader))
	{
		*pnErrorPos += 32;
		return 9;
	}
	*pdwVersion = tSaveHeader.dwVersion;
	if (tSaveHeader.dwVersion != SAVE_VERSION)
	{
		*pnErrorPos += 4;
		if (ptEventCallbackTable)
		{
			*pfNew = TRUE;
			return 9;
		}
		return 1;
	}
	tSaveHeader.szName[15] = 0;
	pszName = ClientGetName(ptClient);
	pszName[15] = 0;
	if (_stricmp(pszName, tSaveHeader.szName))
	{
		*pfNew = FALSE;
		*pnErrorPos += 8;
		return 9;
	}
	dwFlags = tSaveHeader.dwFlags;
	if (dwFlags & 4)
	{
		if (dwFlags & 8)
		{
			*pnErrorPos += 24;
			return 21;
		}
		if (!(ArenaGetFlags(ptGame) & 2048))
		{
			*pnErrorPos += 24;
			return 20;
		}
	}
	else if (ArenaGetFlags(ptGame) & 2048)
	{
		*pnErrorPos += 24;
		return 19;
	}
	dwLevel = (dwFlags >> 8) & 31;
	if ((int)dwLevel < 8 && ptGame->bDifficultyLevel > 1)
	{
		*pnErrorPos += 24;
		return 18;
	}
	if ((int)dwLevel < 4 && ptGame->bDifficultyLevel > 0)
	{
		*pnErrorPos += 24;
		return 17;
	}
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
	*pfNew = FALSE;
	if (tSaveHeader.wClass < 5)
	{
		nClass = tSaveHeader.wClass;
		ClientSetClass(ptClient, nClass);
		ClientSetFlags(ptClient, dwFlags);
		bAct = tSaveHeader.bAct & 15;
		bDifficulty = tSaveHeader.bAct >> 4;
		if (bAct >= 4 || bDifficulty >= 3)
		{
			*pnErrorPos += 88;
			return 9;
		}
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
		*pdwField1c = 221;
		if (tSaveHeader.wField1e > 16 || tSaveHeader.wField1c > 221)
		{
			if (tSaveHeader.wField1e > 16)
				*pnErrorPos += 30;
			else
				*pnErrorPos += 28;
			return 9;
		}
		if (tSaveHeader.wField1e != 16)
			*pdwField1e = tSaveHeader.wField1e;
		if (tSaveHeader.wField1c != 221)
			*pdwField1c = tSaveHeader.wField1c;
		for (i = 0; i < 8; i++)
			ClientSetPair(ptClient, i, tSaveHeader.abHotkeys[i][0], tSaveHeader.abHotkeys[i][1]);
		*pdwLeftSkillId = tSaveHeader.bLeftSkillId;
		*pdwRightSkillId = tSaveHeader.bRightSkillId;
		*pnRead = tSaveHeader.wSize;
		return 0;
	}
	*pnErrorPos += 34;
	return 9;
}

__inline BOOL __fastcall PlrSaveAddSkill(GAME *ptGame, CLIENT *ptClient, UNIT *hUnit, int nSkill, BYTE bLevel)
{
	if (!bLevel)
		return TRUE;
	return SkillsSetLevel(hUnit, nSkill, bLevel, 1);
}

int __fastcall PlrSaveReadQuests(UNIT *hUnit, BYTE *pbData, int nSize, DWORD dwVersion, int *pnRead, int *pnErrorPos)
{
	SAVEQUESTS tQuests;
	SAVEQUESTS *ptQuests;
	PLRINFO *ptPlrInfo;
	int i;

	int nResult;

	*pnRead = 0;
	if (nSize < sizeof(tQuests))
		nResult = 2;
	else
	{
		memcpy(&tQuests, pbData, sizeof(tQuests));
		ptQuests = &tQuests;
		if (ptQuests->dwTag != 560951127)
			nResult = 2;
		else if (ptQuests->dwField04 != 6)
		{
			*pnErrorPos += 4;
			nResult = 2;
		}
		else
		{
			ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
			for (i = 0; i < 3; i++)
				QuestRecordCopyAndSweep(ptPlrInfo->apQuestRecords[i], ptQuests->abQuests[i], 96, 1);
			*pnRead = sizeof(tQuests);
			nResult = 0;
		}
	}
	return nResult;
}

int __fastcall PlrSaveReadWaypoints(UNIT *hUnit, BYTE *pbData, int nSize, DWORD dwVersion, int *pnRead, int *pnErrorPos)
{
	SAVEWAYPOINTS tWaypoints;
	SAVEWAYPOINTS *ptWaypoints;
	PLRINFO *ptPlrInfo;
	int i;

	*pnRead = 0;
	if (nSize < sizeof(tWaypoints))
		return 3;
	memcpy(&tWaypoints, pbData, sizeof(tWaypoints));
	ptWaypoints = &tWaypoints;
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	if (ptWaypoints->wTag != 21335)
		return 3;
	for (i = 0; i < 3; i++)
	{
		if (*(WORD *)ptWaypoints->abWaypoints[i] != 258 && *(WORD *)ptWaypoints->abWaypoints[i] != 257 && *(WORD *)ptWaypoints->abWaypoints[i] != 0)
		{
			*pnErrorPos += i * 24 + 8;
			return 3;
		}
		(void)WaypointCopyAndResetHistory(ptPlrInfo->apwWaypoints[i], (WORD *)ptWaypoints->abWaypoints[i]);
	}
	*pnRead = sizeof(tWaypoints);
	return 0;
}

int __fastcall PlrSaveReadIntro(UNIT *hUnit, BYTE *pbData, int nSize, DWORD dwVersion, int *pnRead, int *pnErrorPos)
{
	SAVEINTRO tIntro;
	int i;
	int nResult;

	*pnRead = 0;
	if (nSize < sizeof(tIntro))
		nResult = 11;
	else
	{
		memcpy(&tIntro, pbData, sizeof(tIntro));
		if (tIntro.wTag != 30465)
			nResult = 11;
		else
		{
			for (i = 0; i < 3; i++)
			{
				PlrIntroSetMetBits(((PLRINFO *)UnitGetPlrInfo(hUnit))->ptIntro[i], tIntro.adwBits0[i]);
				PlrIntroSetIntroducedBits(((PLRINFO *)UnitGetPlrInfo(hUnit))->ptIntro[i], tIntro.adwBits1[i]);
			}
			*pnRead = sizeof(tIntro);
			nResult = 0;
		}
	}
	return nResult;
}

int __fastcall PlrSaveReadStats(GAME *ptGame, UNIT *hUnit, const BYTE *pbData, int nSize, int nStats, DWORD dwVersion, int *pnRead, int *pnErrorPos)
{
	const int *pnValue;
	int nCount, nValue, i;

	*pnRead = 0;
	if (nSize < sizeof(WORD))
		return 4;
	if (*(const WORD *)pbData != 26215)
		return 4;
	pbData += 2;
	if (nSize < 5)
	{
		*pnErrorPos += 2;
		return 4;
	}
	pnValue = (const int *)(pbData + 3);
	nValue = 0;
	nCount = 5;
	for (i = 0; i < nStats; i++)
	{
		if (pbData[i / 8] & (1 << (i & 7)))
		{
			nCount += 4;
			if (nCount > nSize)
				break;
			StatsUnitSetValue(hUnit, i, pnValue[nValue++]);
		}
		else
			StatsUnitSetValue(hUnit, i, 0);
	}
	if (nCount > nSize)
	{
		*pnErrorPos += nCount - 4;
		return 4;
	}
	if (ArenaTestNoActChange(ptGame))
	{
		StatsUnitSetValue(hUnit, 6, StatsUnitCalcMaxHp(hUnit));
		StatsUnitSetValue(hUnit, 8, StatsUnitCalcMaxMana(hUnit));
	}
	StatsUnitSetValue(hUnit, 10, StatsUnitCalcMaxStamina(hUnit));
	*pnRead = nCount;
	return 0;
}

int __fastcall PlrSaveReadSkills(GAME *ptGame, CLIENT *ptClient, UNIT *hUnit, const BYTE *pbData, int nSize, DWORD dwUnused, DWORD dwVersion, int *pnRead, int *pnErrorPos)
{
	int nClass, nSkill, nRead, i;
	BYTE bLevel;
	const BYTE *pbLevel;

	*pnRead = 0;
	if ((DWORD)nSize < sizeof(WORD))
		return 5;
	if (*(const WORD *)pbData != 26217)
		return 5;
	nClass = (int)ClientGetClass(ptClient);
	if (sganSkillCount[nClass] + 2 > nSize)
	{
		*pnErrorPos += 2;
		return 5;
	}
	pbLevel = pbData + 2;
	i = 0;
	for (nSkill = sganSkillFirst[nClass]; nSkill < sganSkillFirst[nClass] + sganSkillCount[nClass]; nSkill++)
	{
		bLevel = pbLevel[i++];
		if (!PlrSaveAddSkill(ptGame, ptClient, hUnit, nSkill, bLevel))
		{
			*pnErrorPos += nSkill + 2;
			return 5;
		}
	}
	SCmdSendSkillList(ptClient, hUnit);
	nRead = sganSkillCount[nClass] + 2;
	if (nRead > nSize)
	{
		*pnErrorPos += nSize;
		return 5;
	}
	PlayerPetsUpdateMax(hUnit);
	*pnRead = nRead;
	return 0;
}

int __fastcall PlrSaveReadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached);
int __fastcall PlrSaveNewCharacter(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit);

struct PLRSAVEDUPE
{
	DWORD dwItemCode;
	int nModClass;
	int nLevelId;
	DWORD dwInitSeed;
	DWORD dwItemSeed;
};

int __fastcall PlrSaveReadItems(GAME *ptGame, CLIENT *ptClient, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead, ITEMSAVELIST *ptList, BYTE *pbStop, int *pnErrorPos)
{
	ITEMSAVE tItemSave;
	ITEMSAVE *ptListed;
	UNIT *hParent;
	DWORD dwItem;
	WORD wCount;
	int nAttached, nInnerAttached, nInnerAttached2, nRead, nResult, i, j, k;
	BOOL fSkip;
	int nItemSize;
	struct PLRSAVEDUPE atDupes[1024];
	int nDupes;

	if (dwVersion && dwVersion < SAVE_VERSION)
		return 7;
	if ((DWORD)nSize < sizeof(WORD))
		return 7;
	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 7;
	nSize -= 2;
	pbData += 2;
	if ((DWORD)nSize < sizeof(WORD))
	{
		*pnErrorPos += 2;
		return 7;
	}
	wCount = *(WORD *)pbData;
	pbData += 2;
	nSize -= 2;
	nRead = 4;
	nDupes = 0;
	for (dwItem = 0; dwItem < (DWORD)wCount; dwItem++)
	{
		if (pbStop && pbStop == pbData)
			break;
		memset(&tItemSave, 0, sizeof(tItemSave));
		if ((DWORD)nSize < sizeof(WORD))
		{
			*pnErrorPos += nRead;
			return 7;
		}
		if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		{
			*pnErrorPos += nRead;
			return 7;
		}
		pbData += 2;
		nRead += 2;
		nSize -= 2;
		nItemSize = ItemSaveUnpack(&tItemSave, pbData);
		if (!nItemSize)
		{
			*pnErrorPos += nRead;
			return 7;
		}
		pbData += nItemSize;
		nSize -= nItemSize;
		nRead += nItemSize;
		if (nSize < 0)
		{
			*pnErrorPos += nRead;
			return 7;
		}
		if (tItemSave.nId == -1)
			continue;
		atDupes[nDupes].dwItemCode = tItemSave.dwItemCode;
		atDupes[nDupes].nModClass = tItemSave.nModClass;
		atDupes[nDupes].nLevelId = tItemSave.nLevelId;
		atDupes[nDupes].dwInitSeed = tItemSave.dwInitSeed;
		atDupes[nDupes].dwItemSeed = tItemSave.dwItemSeed;
		for (k = 0; k < nDupes; k++)
		{
			if ((tItemSave.bSpecMods == 6 || tItemSave.bSpecMods == 7) && tItemSave.dwItemCode == atDupes[k].dwItemCode && tItemSave.nModClass == atDupes[k].nModClass && tItemSave.nLevelId == atDupes[k].nLevelId && tItemSave.dwInitSeed == atDupes[k].dwInitSeed && tItemSave.dwItemSeed == atDupes[k].dwItemSeed)
			{
				ErrorManagerLogTo("", "[UnitLoadInventoryFromStream] Deleting duped item");
				for (i = 0; i < tItemSave.bNumItemsAttached; i++)
				{
					memset(&tItemSave, 0, sizeof(tItemSave));
					if ((DWORD)nSize < sizeof(WORD))
					{
						*pnErrorPos += nRead;
						return 7;
					}
					if (*(WORD *)pbData != SAVE_TAG_ITEMS)
					{
						*pnErrorPos += nRead;
						return 7;
					}
					pbData += 2;
					nRead += 2;
					nSize -= 2;
					nItemSize = ItemSaveUnpack(&tItemSave, pbData);
					if (!nItemSize)
					{
						*pnErrorPos += nRead;
						return 7;
					}
					pbData += nItemSize;
					nSize -= nItemSize;
					nRead += nItemSize;
					if (nSize < 0)
					{
						*pnErrorPos += nRead;
						return 7;
					}
				}
				goto lbNext;
			}
		}
		nDupes++;
		nAttached = 0;
		hParent = NULL;
		fSkip = FALSE;
		if (fCorpse)
		{
			nResult = PlrSaveReadItem(ptGame, hUnit, &tItemSave, &hParent, &nAttached);
			if (nResult)
			{
				*pnErrorPos += nRead;
				return nResult;
			}
		}
		else
		{
			if (ptList)
			{
				for (j = 0; j < ptList->nCount; j++)
				{
					ptListed = &ptList->atItem[j];
					if (tItemSave.bMode != ptListed->bMode)
						continue;
					switch (tItemSave.bMode)
					{
					case 0:
						if (tItemSave.dwX == ptListed->dwX && tItemSave.dwY == ptListed->dwY && tItemSave.bPage == ptListed->bPage && tItemSave.bLocation == ptListed->bLocation)
							goto listed;
						break;
					case 2:
						if (tItemSave.dwX == ptListed->dwX && tItemSave.bPage == ptListed->bPage && tItemSave.bLocation == ptListed->bLocation)
							goto listed;
						break;
					default:
						if (tItemSave.bPage == ptListed->bPage && tItemSave.bLocation == ptListed->bLocation)
							goto listed;
						break;
					}
				}
				fSkip = TRUE;
				nAttached = tItemSave.bNumItemsAttached;
				goto attached;
			}
listed:
			nResult = PlrMsgLoadItem(ptGame, ptClient, hUnit, &tItemSave, &hParent, &nAttached);
			if (nResult)
				continue;
		}
attached:
		for (i = 0; i < nAttached; i++)
		{
			memset(&tItemSave, 0, sizeof(tItemSave));
			if ((DWORD)nSize < sizeof(WORD))
			{
				*pnErrorPos += nRead;
				return 7;
			}
			if (*(WORD *)pbData != SAVE_TAG_ITEMS)
			{
				*pnErrorPos += nRead;
				return 7;
			}
			pbData += 2;
			nRead += 2;
			nSize -= 2;
			nItemSize = ItemSaveUnpack(&tItemSave, pbData);
			if (!nItemSize)
			{
				*pnErrorPos += nRead;
				return 7;
			}
			pbData += nItemSize;
			nSize -= nItemSize;
			nRead += nItemSize;
			if (nSize < 0)
			{
				*pnErrorPos += nRead;
				return 7;
			}
			if (tItemSave.nId == -1)
				continue;
			if (fCorpse)
			{
				nResult = PlrSaveReadItem(ptGame, hUnit, &tItemSave, &hParent, &nInnerAttached);
				if (nResult)
				{
					*pnErrorPos += nRead;
					return nResult;
				}
			}
			else if (!fSkip)
				PlrMsgLoadItem(ptGame, ptClient, hUnit, &tItemSave, &hParent, &nInnerAttached2);
		}
lbNext:
		;
	}
	*pnRead = nRead;
	return 0;
}

int __fastcall PlrSaveReadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached)
{
	UNIT *hItem;

	hItem = PlrSaveRecreateItem(ptGame, NULL, hUnit, ptItemSave);
	if (!hItem)
		return 13;
	if (hItem->dwMode)
	{
		int nResult;

		if (hItem->dwMode != 6)
			return 13;
		if (!*phParent)
			return 13;
		UnitSetMode(hItem, 4);
		if (!ITEMSModeSocketGem(ptGame, hUnit, hItem->dwId, (*phParent)->dwId, &nResult, FALSE, TRUE, FALSE))
			return 13;
	}
	else
	{
		DWORD dwX, dwY;

		UnitSetMode(hItem, 4);
		dwX = ptItemSave->dwX;
		dwY = ptItemSave->dwY;
		UnitSetX(hItem, dwX);
		UnitSetY(hItem, dwY);
		if (!ITEMSModePlaceCursorItem(ptGame, hUnit, hItem->dwId, (int)UnitGetX(hItem), (int)UnitGetY(hItem), FALSE, FALSE, NULL))
			return 13;
	}
	if (ptItemSave->bNumItemsAttached > 0)
		*phParent = hItem;
	*pnAttached = ptItemSave->bNumItemsAttached;
	return 0;
}

int __fastcall PlrSaveReadCorpses(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead, int *pnErrorPos)
{
	CLIENT *ptClient;
	UNIT *hCorpse;
	DWORD dwCorpse;
	WORD wCount;
	int nRead, nItemsRead, nLength, nResult;

	*pnRead = 0;
	if (dwVersion && dwVersion < SAVE_VERSION)
		return 1;
	if ((DWORD)nSize < sizeof(WORD))
		return 8;
	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 8;
	nSize -= 2;
	pbData += 2;
	if ((DWORD)nSize < sizeof(WORD))
	{
		*pnErrorPos += 2;
		return 8;
	}
	wCount = *(WORD *)pbData;
	pbData += 2;
	nSize -= 2;
	nRead = 4;
	dwCorpse = 0;
	if (dwCorpse < (DWORD)wCount)
	while (1)
	{
		*pnErrorPos += nRead;
		if ((DWORD)nSize < 12)
			return 8;
		hCorpse = SUnitCreate(UNIT_PLAYER, hUnit->dwClassId, 0, 0, ptGame, NULL, 1, 17, 0);
		if (!hCorpse)
		{
			*pnErrorPos += 12;
			return 8;
		}
		hCorpse->dwFlags0 &= ~4;
		ptClient = SUnitGetClient(hUnit);
		SUnitSetClient(hCorpse, ptClient);
		UnitSetPlayerName(hCorpse, ClientGetName(ptClient));
		SUnitInitSeed(hCorpse, (D2SEED *)&ptGame->ptAct[NUM_ACTS]);
		StatsUnitSetActiveStateBit(hCorpse, 7, 1);
		hCorpse->dwFlags0 &= ~16;
		INVENTORYSetOwnerId(hCorpse->ptInventory, hUnit->dwId);
		*pnErrorPos += 12;
		nResult = PlrSaveReadItems(ptGame, ptClient, hCorpse, pbData + 12, dwVersion, nSize - 12, TRUE, &nItemsRead, NULL, NULL, pnErrorPos);
		if (nResult)
			return nResult;
		*pnErrorPos -= 12;
		nLength = nItemsRead + 12;
		INVENTORYAppendTrackedNode(hUnit->ptInventory, hCorpse->dwId, 0, 1);
		SCmdSendAllCorpse(ptGame, hUnit->dwId, hCorpse->dwId, 1);
		*pnErrorPos -= nRead;
		pbData += nLength;
		nSize -= nLength;
		nRead += nLength;
		if (nSize < 0)
			return 8;
		dwCorpse++;
		if (dwCorpse >= (DWORD)wCount)
			break;
	}
	*pnRead = nRead;
	return 0;
}

static __inline int PlrSaveReadHireling(UNIT *hUnit, BYTE *pbData, int nSize, int *pnRead)
{
	*pnRead = 0;
	if ((DWORD)nSize < 8 || *(WORD *)pbData != SAVE_TAG_ITEMS)
		return 10;
	INVENTORYAppendTrackedNode(hUnit->ptInventory, *(DWORD *)(pbData + 2), *(WORD *)(pbData + 6), 0);
	*pnRead = 8;
	return 0;
}

static __inline int PlrSaveReadNothing(UNIT *hUnit, BYTE *pbData, int nSize, int *pnRead)
{
	*pnRead = 0;
	return 0;
}

int __fastcall PlrSaveReadCharacter(GAME *ptGame, CLIENT *ptClient, BYTE *pbData, int nSize, UNIT **phUnit, int *pnErrorPos)
{
	PLRINFO *ptPlrInfo;
	UNIT *hUnit;
	DWORD dwVersion, dwField1e, dwUnused, dwLeftSkillId, dwRightSkillId;
	BOOL fNew;
	int nRead, nResult, nLife, nMana;
	int nGold;
	BYTE *pbEnd, *pbStop;
	DWORD dwClass;

	hUnit = NULL;
	pbEnd = pbData + nSize;
	*phUnit = NULL;
	*pnErrorPos = 0;
	nResult = PlrSaveReadHeader(ptGame, ptClient, pbData, nSize, &hUnit, &fNew, &dwVersion, &dwField1e, &dwUnused, &dwLeftSkillId, &dwRightSkillId, &nRead, pnErrorPos);
	if (nResult)
		return nResult;
	if (fNew)
		return PlrSaveNewCharacter(ptGame, ptClient, phUnit);
	*phUnit = hUnit;
	nSize -= nRead;
	pbData += nRead;
	*pnErrorPos += nRead;
	if (nSize <= 0)
		return 14;
	nResult = PlrSaveReadQuests(hUnit, pbData, nSize, dwVersion, &nRead, pnErrorPos);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbData += nRead;
	*pnErrorPos += nRead;
	if (nSize <= 0)
		return 14;
	nResult = PlrSaveReadWaypoints(hUnit, pbData, nSize, dwVersion, &nRead, pnErrorPos);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbData += nRead;
	*pnErrorPos += nRead;
	if (nSize <= 0)
		return 14;
	nResult = PlrSaveReadIntro(hUnit, pbData, nSize, dwVersion, &nRead, pnErrorPos);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbData += nRead;
	*pnErrorPos += nRead;
	if (nSize <= 0)
		return 14;
	nResult = PlrSaveReadStats(ptGame, hUnit, pbData, nSize, 16, dwVersion, &nRead, pnErrorPos);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbData += nRead;
	*pnErrorPos += nRead;
	if (nSize <= 0)
		return 14;
	nLife = StatsUnitGetValue(hUnit, 6);
	nMana = StatsUnitGetValue(hUnit, 8);
	nGold = StatsUnitGetValue(hUnit, 14);
	if (nGold < 0 || nGold > (int)UnitCalcGoldLimit(hUnit))
		UnitStatSet(hUnit, 14, 0);
	nGold = StatsUnitGetValue(hUnit, 15);
	if (nGold < 0 || nGold > (int)UnitCalcGoldBankLimit(hUnit))
		UnitStatSet(hUnit, 15, 0);
	nResult = PlrSaveReadSkills(ptGame, ptClient, hUnit, pbData, nSize, dwUnused, dwVersion, &nRead, pnErrorPos);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbData += nRead;
	*pnErrorPos += nRead;
	if (nSize <= 0)
		return 14;
	if (dwLeftSkillId)
		SkillsSetCurrent(hUnit, TRUE, (int)dwLeftSkillId);
	if (dwRightSkillId)
		SkillsSetCurrent(hUnit, FALSE, (int)dwRightSkillId);
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	ptPlrInfo->dwLeftSkillId = dwLeftSkillId;
	ptPlrInfo->dwRightSkillId = dwRightSkillId;
	pbStop = pbEnd;
	if (pbStop)
	{
		pbStop -= 8;
		if (*(WORD *)pbStop != SAVE_TAG_ITEMS)
			pbStop = NULL;
	}
	if (pbStop)
	{
		pbStop -= 4;
		if (*(WORD *)pbStop != SAVE_TAG_ITEMS)
			pbStop = NULL;
	}
	if (pbStop && *(WORD *)(pbStop + 2))
		pbStop = NULL;
	nResult = PlrSaveReadItems(ptGame, ptClient, hUnit, pbData, dwVersion, nSize, FALSE, &nRead, NULL, pbStop, pnErrorPos);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbData += nRead;
	*pnErrorPos += nRead;
	if (nSize <= 0)
		return 14;
	nResult = PlrSaveReadCorpses(ptGame, hUnit, pbData, dwVersion, nSize, &nRead, pnErrorPos);
	if (nResult)
		return nResult;
	nSize -= nRead;
	*pnErrorPos += nRead;
	if (nSize <= 0)
		return 14;
	pbData += nRead;
	nResult = PlrSaveReadHireling(hUnit, pbData, nSize, &nRead);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbData += nRead;
	*pnErrorPos += nRead;
	if (nSize < 0)
		return 14;
	nResult = PlrSaveReadNothing(hUnit, pbData, nSize, &nRead);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbData += nRead;
	*pnErrorPos += nRead;
	if (nSize < 0)
		return 14;
	StatsUnitSetValue(hUnit, 6, nLife);
	StatsUnitSetValue(hUnit, 8, nMana);
	StatsUnitSetValue(hUnit, 68, 100);
	StatsUnitSetValue(hUnit, 67, 75);
	StatsUnitSetValue(hUnit, 69, 100);
	dwClass = hUnit->dwClassId;
	StatsUnitSetValue(hUnit, 30, DataTblsGetExperience(dwClass, StatsUnitGetBaseValue(hUnit, 12)));
	return 0;
}

int __fastcall PlrSaveNewCharacter(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit)
{
	PLRINFO *ptPlrInfo;
	UNIT *hUnit;
	BYTE bAct;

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
			SkillsSetCurrent(hUnit, FALSE, SKILL_SORCERESS_START);
			ptPlrInfo->dwRightSkillId = 36;
			break;
		case 2:
			SkillsSetCurrent(hUnit, FALSE, SKILL_RAISESKELETON);
			ptPlrInfo->dwRightSkillId = 70;
			break;
		}
	}
	QuestsPlayerStarted(ptGame, hUnit, TRUE);
	*phUnit = hUnit;
	return 0;
}

int __fastcall PlrSaveLoadFile(GAME *ptGame, CLIENT *ptClient, const char *pszName, UNIT **phUnit)
{
	char szFile[500];
	char szPath[1024];
	BYTE abBuffer[SAVE_BUFFER_SIZE];
	UNIT *hUnit;
	FILE *pFile;
	DWORD dwRead;
	int nResult;
	int nErrorPos;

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
			nErrorPos = 0;
			nResult = PlrSaveReadCharacter(ptGame, ptClient, abBuffer, (int)dwRead, &hUnit, &nErrorPos);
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
		SkillsSetCurrent(hUnit, FALSE, ptTemplate->Skill[ptTemplate->RightSkill - 1]);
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

static int PlrSaveReadFromClient(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit)
{
	BYTE *pbBuffer;
	int nUsed, nResult;
	int nErrorPos;

	*phUnit = NULL;
	pbBuffer = ClientGetBuffer(ptClient);
	nUsed = ClientGetBufferUsed(ptClient);
	if (!nUsed)
		return 14;
	nErrorPos = 0;
	nResult = PlrSaveReadCharacter(ptGame, ptClient, pbBuffer, nUsed, phUnit, &nErrorPos);
	if (nResult)
		return nResult;
	if (*phUnit)
	{
		if (PlrSaveIsClientGame(ptGame))
			ClientFreeBuffer(ptClient);
		QuestsPlayerStarted(ptGame, *phUnit, FALSE);
	}
	return nResult;
}

extern int PlrSaveReadFromDisk(GAME *ptGame, CLIENT *ptClient, char *szName, UNIT **phUnit);
__inline int PlrSaveReadFromDisk(GAME *ptGame, CLIENT *ptClient, char *szName, UNIT **phUnit)
{
	UNIT *hUnit;
	int nResult;

	hUnit = NULL;
	nResult = PlrSaveLoadFile(ptGame, ptClient, szName, &hUnit);
	if (hUnit)
		QuestsPlayerStarted(ptGame, hUnit, FALSE);
	*phUnit = hUnit;
	return nResult;
}

int __fastcall PlrSaveLoadCharacter(GAME *ptGame, CLIENT *ptClient, char *szName, DWORD dwArg, UNIT **phUnit)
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
			nResult = PlrSaveReadFromClient(ptGame, ptClient, phUnit);
			if (nResult)
				return nResult;
		}
		else
		{
			if (dwArg)
				nResult = PlrSaveReadFromDisk(ptGame, ptClient, szName, phUnit);
			if (!*phUnit)
				nResult = PlrSaveNewCharacter(ptGame, ptClient, phUnit);
		}
#line 3800
		D2ASSERT(*phUnit);
	}
	PlayerPetsUpdateMax(*phUnit);
	return nResult;
}
