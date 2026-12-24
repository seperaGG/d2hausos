#include <windows.h>
#include <stdio.h>
#include "../D2game.h"
#define D2_THIS_FILE "C:\\D2\\Source\\D2Game\\PLAYER\\PlrSave.cpp"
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
UNIT * __fastcall PlrSaveRecreateItem(GAME *ptGame, ITEMSAVE *ptItemSave);

DWORD gdwPlrSaveEnabled = 1;

static const int sganSkillFirst[5] = { 6, 36, 66, 96, 126 };
static const int sganSkillCount[5] = { 30, 30, 30, 30, 30 };

#line 128
int __fastcall PlrMsgLoadItem(GAME *ptGame, UNIT *hUnit, struct ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached)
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
#line 309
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
#line 341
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
#line 369
		tSaveHeader.bLeftSkillId = (BYTE)SkillsGetNodeType(hSkill);
	hSkill = (void *)UnitGetRightSkill(hPlayer);
	if (hSkill)
		tSaveHeader.bRightSkillId = (BYTE)SkillsGetNodeType(hSkill);
	if (hClient)
	{
		tSaveHeader.bAct = ClientGetAct(hClient);
	}
#line 377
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
#line 423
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
#line 471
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
#line 518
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
#line 551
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
#line 659
		D2FATAL("Out of memory in save buffer.\n");
	}
	*(WORD *)pbBuffer = 26217;
	pbBuffer += 2;
	hClient = SUnitGetClient(hUnit);
#line 668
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
#line 743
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

void __fastcall PlrSaveToDatabase(GAME *ptGame, UNIT *hUnit, const char *pszName, const char *pszAccount, BOOL fTrade, DWORD dwTokenResult)
{
	BYTE abBuffer[SAVE_BUFFER_SIZE];
	int nLength;

	if (!gdwPlrSaveEnabled)
		return;
	nLength = PlrSaveWriteCharacter(ptGame, hUnit, pszName, abBuffer + 2, SAVE_BUFFER_SIZE, fTrade);
	if (nLength <= 0)
	{
#line 1094
		D2FATAL("Unable to save player to stream.\n");
	}
	nLength += 2;
	*(WORD *)abBuffer = (WORD)nLength;
	if (ptEventCallbackTable)
	{
		if (ptEventCallbackTable->fpSaveDatabaseCharacter)
		{
#line 1182
			D2ASSERTMSG(!IsBadCodePtr((FARPROC)ptEventCallbackTable->fpSaveDatabaseCharacter), "ptEventCallbackTable->fpSaveDatabaseCharacter");
			((PFNSAVEDATABASECHARACTER)ptEventCallbackTable->fpSaveDatabaseCharacter)(&ptGame->dwDatabase, pszName, pszAccount, abBuffer, nLength, dwTokenResult);
		}
	}
}

#line 1199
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

void __fastcall PlrSaveCharacter(GAME *ptGame, UNIT *hUnit, const char *pszName)
{
	char szAccount[16];
	BYTE abBuffer[SAVE_BUFFER_SIZE];
	CLIENT *ptClient;
	DWORD dwType, dwId, dwTokenResult;
	BOOL fTrade;
	int nLength;

	if (!hUnit)
		return;
	if (ArenaHasGuild(ptGame) && GuildsGetData(ptGame) && !GuildsGetEmblemChanged(GuildsGetData(ptGame)) && !(hUnit->dwFlags & 2))
		return;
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
	if (ptGame->bGameType != 1 && ptGame->bGameType != 2)
	{
		if (ptEventCallbackTable)
		{
			PlrSaveToDatabase(ptGame, hUnit, pszName, szAccount, fTrade, dwTokenResult);
			return;
		}
		PlrSaveToFile(ptGame, hUnit, pszName, abBuffer, fTrade);
		return;
	}
	if (ClientGetBuffer(ptClient))
		ClientFreeBuffer(ptClient);
	nLength = PlrSaveWriteCharacter(ptGame, hUnit, pszName, abBuffer, SAVE_BUFFER_SIZE, fTrade);
#line 1248
	D2ASSERT(nLength > 0);
	DWORD dwClientId = ClientGetId(ptClient);
	ClientsAppendData(dwClientId, abBuffer, nLength, nLength, FALSE);
	ClientSetDataSending(ptClient);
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
	if (tSaveHeader.dwVersion != SAVE_VERSION)
	{
		if (!ptEventCallbackTable)
			goto lbOne;
		*pfNew = TRUE;
		return 9;
	}
	tSaveHeader.szName[15] = 0;
	pszName = ClientGetName(ptClient);
	pszName[15] = 0;
	if (_stricmp(pszName, tSaveHeader.szName))
	{
		*pfNew = FALSE;
		goto lbOne;
	}
	dwFlags = tSaveHeader.dwFlags;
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
	*pfNew = FALSE;
	nClass = tSaveHeader.wClass;
	ClientSetClass(ptClient, nClass);
	ClientSetFlags(ptClient, dwFlags);
	bAct = tSaveHeader.bAct & 15;
	bDifficulty = tSaveHeader.bAct >> 4;
	if (bAct >= 4 || bDifficulty >= 3)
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
	*pdwField1c = 221;
	if (tSaveHeader.wField1e > 16 || tSaveHeader.wField1c > 221)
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
	if (tSaveHeader.wField1c != 221)
		*pdwField1c = tSaveHeader.wField1c;
	for (i = 0; i < 8; i++)
		ClientSetPair(ptClient, i, tSaveHeader.abHotkeys[i][0], tSaveHeader.abHotkeys[i][1]);
	*pdwLeftSkillId = tSaveHeader.bLeftSkillId;
	*pdwRightSkillId = tSaveHeader.bRightSkillId;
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

extern char sgszEmpty;

int __fastcall PlrSaveReadWaypoints(UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int *pnRead)
{
	SAVEWAYPOINTS tWaypoints;
	SAVEWAYPOINTS *ptWaypoints;
	PLRINFO *ptPlrInfo;
	int i;

	*pnRead = 0;
	memcpy(&tWaypoints, pbData, sizeof(tWaypoints));
	ptWaypoints = &tWaypoints;
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	if (ptWaypoints->wTag != 21335)
	{
		ErrorManagerLogTo(&sgszEmpty, "Character '%s' has a bad waypoints record!", ptPlrInfo->szName);
		ErrorManagerLogHex(&sgszEmpty, "    ", &tWaypoints, sizeof(tWaypoints));
		return 3;
	}
	for (i = 0; i < 3; i++)
	{
		if (*(WORD *)ptWaypoints->abWaypoints[i] != 258 && *(WORD *)ptWaypoints->abWaypoints[i] != 257 && *(WORD *)ptWaypoints->abWaypoints[i] != 0)
		{
			ErrorManagerLogTo(&sgszEmpty, "Character '%s' has a waypoints record width a bad version!", ptPlrInfo->szName);
			ErrorManagerLogHex(&sgszEmpty, "    ", &tWaypoints, sizeof(tWaypoints));
		}
		(void)WaypointCopyAndResetHistory(ptPlrInfo->apwWaypoints[i], (WORD *)ptWaypoints->abWaypoints[i]);
	}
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
	PlayerPetsUpdateMax(hUnit);
	*pnRead = nRead;
	return 0;
}

int __fastcall PlrSaveReadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached);
int __fastcall PlrSaveNewCharacter(GAME *ptGame, CLIENT *ptClient, UNIT **phUnit);

int __fastcall PlrSaveReadItems(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, BOOL fCorpse, int *pnRead, struct ITEMSAVELIST *ptList)
{
	ITEMSAVE tItemSave;
	ITEMSAVE *ptListed;
	UNIT *hParent;
	DWORD dwItem;
	WORD wCount;
	int nAttached, nInnerAttached, nInnerAttached2, nRead, nResult, i, j;
	BOOL fSkip;
	int nItemSize;

	if (dwVersion && dwVersion < SAVE_VERSION)
		return 1;
	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 14;
	pbData += 2;
	wCount = *(WORD *)pbData;
	pbData += 2;
	nRead = 4;
	nSize -= 4;
	for (dwItem = 0; dwItem < (DWORD)wCount; dwItem++)
	{
		memset(&tItemSave, 0, sizeof(tItemSave));
		if (*(WORD *)pbData != SAVE_TAG_ITEMS)
			return 14;
		pbData += 2;
		nItemSize = ItemSaveUnpack(&tItemSave, pbData);
		pbData += nItemSize;
		nSize -= nItemSize + 2;
		nRead += nItemSize + 2;
		nAttached = 0;
		hParent = NULL;
		fSkip = FALSE;
		if (fCorpse)
		{
			nResult = PlrSaveReadItem(ptGame, hUnit, &tItemSave, &hParent, &nAttached);
			if (nResult)
				return nResult;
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
			nResult = PlrMsgLoadItem(ptGame, hUnit, &tItemSave, &hParent, &nAttached);
			if (nResult)
				continue;
		}
attached:
		for (i = 0; i < nAttached; i++)
		{
			memset(&tItemSave, 0, sizeof(tItemSave));
			if (*(WORD *)pbData != SAVE_TAG_ITEMS)
				return 14;
			pbData += 2;
			nItemSize = ItemSaveUnpack(&tItemSave, pbData);
			pbData += nItemSize;
			nSize -= nItemSize + 2;
			nRead += nItemSize + 2;
			if (fCorpse)
			{
				nResult = PlrSaveReadItem(ptGame, hUnit, &tItemSave, &hParent, &nInnerAttached);
				if (nResult)
					return nResult;
			}
			else if (!fSkip)
			{
				nResult = PlrMsgLoadItem(ptGame, hUnit, &tItemSave, &hParent, &nInnerAttached2);
				if (nResult)
					return nResult;
			}
		}
	}
	*pnRead = nRead;
	return 0;
}

int __fastcall PlrSaveReadItem(GAME *ptGame, UNIT *hUnit, ITEMSAVE *ptItemSave, UNIT **phParent, int *pnAttached)
{
	UNIT *hItem;

	hItem = PlrSaveRecreateItem(ptGame, ptItemSave);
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

int __fastcall PlrSaveReadCorpses(GAME *ptGame, UNIT *hUnit, BYTE *pbData, DWORD dwVersion, int nSize, int *pnRead)
{
	CLIENT *ptClient;
	UNIT *hCorpse;
	DWORD dwCorpse;
	WORD wCount;
	int nRead, nItemsRead, nLength, nResult;

	*pnRead = 0;
	if (dwVersion && dwVersion < SAVE_VERSION)
		return 1;
	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 14;
	pbData += 2;
	wCount = *(WORD *)pbData;
	pbData += 2;
	nSize -= 4;
	nRead = 4;
	dwCorpse = 0;
	if (dwCorpse < (DWORD)wCount)
	while (1)
	{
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
		nResult = PlrSaveReadItems(ptGame, hCorpse, pbData + 12, dwVersion, nSize - 12, TRUE, &nItemsRead, NULL);
		if (nResult)
			return nResult;
		nLength = nItemsRead + 12;
		INVENTORYAppendTrackedNode(hUnit->ptInventory, hCorpse->dwId, 0, 1);
		SCmdSendAllCorpse(ptGame, hUnit->dwId, hCorpse->dwId, 1);
		pbData += nLength;
		nSize -= nLength;
		nRead += nLength;
		dwCorpse++;
		if (dwCorpse >= (DWORD)wCount)
			break;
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

static __inline int PlrSaveReadHireling(UNIT *hUnit, BYTE *pbData, int *pnRead)
{
	*pnRead = 0;
	if (*(WORD *)pbData != SAVE_TAG_ITEMS)
		return 14;
	INVENTORYAppendTrackedNode(hUnit->ptInventory, *(DWORD *)(pbData + 2), *(WORD *)(pbData + 6), 0);
	*pnRead = 8;
	return 0;
}

int __fastcall PlrSaveReadCharacter(GAME *ptGame, CLIENT *ptClient, BYTE *pbData, int nSize, UNIT **phUnit)
{
	PLRINFO *ptPlrInfo;
	UNIT *hUnit;
	DWORD dwVersion, dwField1e, dwUnused, dwLeftSkillId, dwRightSkillId;
	BOOL fNew;
	int nRead, nResult, nLife, nMana;
	int nGold;
	BYTE *pbCur;

	hUnit = NULL;
	*phUnit = NULL;
	if ((DWORD)nSize < sizeof(SAVEHEADER))
		return 9;
	nResult = PlrSaveReadHeader(ptGame, ptClient, pbData, &hUnit, &fNew, &dwVersion, &dwField1e, &dwUnused, &dwLeftSkillId, &dwRightSkillId, &nRead);
	if (nResult)
		return nResult;
	if (fNew)
		return PlrSaveNewCharacter(ptGame, ptClient, phUnit);
	*phUnit = hUnit;
	nSize -= nRead;
	pbCur = pbData + nRead;
	nResult = PlrSaveReadQuests(hUnit, pbCur, &nRead);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadWaypoints(hUnit, pbCur, dwVersion, &nRead);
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
		SkillsSetCurrent(hUnit, TRUE, (int)dwLeftSkillId);
	if (dwRightSkillId)
		SkillsSetCurrent(hUnit, FALSE, (int)dwRightSkillId);
	ptPlrInfo = (PLRINFO *)UnitGetPlrInfo(hUnit);
	ptPlrInfo->dwLeftSkillId = dwLeftSkillId;
	ptPlrInfo->dwRightSkillId = dwRightSkillId;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadItems(ptGame, hUnit, pbCur, dwVersion, nSize, FALSE, &nRead, NULL);
	if (nResult)
		return nResult;
	nSize -= nRead;
	pbCur += nRead;
	nResult = PlrSaveReadCorpses(ptGame, hUnit, pbCur, dwVersion, nSize, &nRead);
	if (nResult)
		return nResult;
	nResult = PlrSaveReadHireling(hUnit, pbCur + nRead, &nRead);
	if (nResult)
		return nResult;
	nRead = 0;
	StatsUnitSetValue(hUnit, 6, nLife);
	StatsUnitSetValue(hUnit, 8, nMana);
	StatsUnitSetValue(hUnit, 68, 100);
	StatsUnitSetValue(hUnit, 67, 75);
	StatsUnitSetValue(hUnit, 69, 100);
	StatsUnitSetValue(hUnit, 30, DataTblsGetExperience(hUnit->dwClassId, StatsUnitGetBaseValue(hUnit, 12)));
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
			nResult = PlrSaveReadCharacter(ptGame, ptClient, abBuffer, (int)dwRead, &hUnit);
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

	*phUnit = NULL;
	pbBuffer = ClientGetBuffer(ptClient);
	nUsed = ClientGetBufferUsed(ptClient);
	if (!nUsed)
		return 14;
	nResult = PlrSaveReadCharacter(ptGame, ptClient, pbBuffer, nUsed, phUnit);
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
#line 3055
		D2ASSERT(*phUnit);
	}
	PlayerPetsUpdateMax(*phUnit);
	return nResult;
}
