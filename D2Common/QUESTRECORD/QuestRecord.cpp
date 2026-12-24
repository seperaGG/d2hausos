#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Common\\QuestRecord\\QuestRecord.cpp"
#include "../D2Common.h"
#include "../D2CommonFog.h"
#include "../D2CommonExt.h"
#include "D2Macros.h"
#include "FogImports.h"

void __stdcall QuestRecordSetBit(PTQUESTBITARRAY ptArray, DWORD nWord, DWORD nBit)
{
	BitManipSetBit(ptArray->pBits, nWord * 16 + nBit);
}

void __stdcall QuestRecordClearBit(PTQUESTBITARRAY ptArray, DWORD nWord, DWORD nBit)
{
	BitManipClearBit(ptArray->pBits, nWord * 16 + nBit);
}

void __stdcall QuestRecordClearMidBits(PTQUESTBITARRAY ptArray, DWORD nWord)
{
	DWORD nBit;
	int nLeft;

	nBit = nWord * 16 + 2;
	for (nLeft = 10; nLeft != 0; nLeft--, nBit++)
		BitManipClearBit(ptArray->pBits, nBit);
}

PTQUESTBITARRAY __stdcall QuestRecordNew(void *pPool)
{
	PTQUESTBITARRAY hQuestRecord;
	BYTE *pBits;

#line 74
	hQuestRecord = (PTQUESTBITARRAY)D2ALLOCPOOL(pPool, sizeof(QUESTBITARRAY));
#line 75
	pBits = (BYTE *)D2ALLOCPOOL(pPool, 96);
	memset(pBits, 0, 96);
	BitManipInitBuffer(hQuestRecord, pBits, 96);
	return hQuestRecord;
}

void __stdcall QuestRecordFree(void *pPool, PTQUESTBITARRAY hQuestRecord)
{
	if (hQuestRecord == NULL)
		return;
#line 90
	D2FREEPOOL(pPool, hQuestRecord->pBits);
#line 91
	D2FREEPOOL(pPool, hQuestRecord);
}

void __stdcall QuestRecordCopyAndSweep(PTQUESTBITARRAY hQuestRecord, void *pSrc, WORD wBufSize, DWORD fSweep)
{
	int i;

#line 104
	D2ASSERT(wBufSize == NUM_QUEST_WORDS*sizeof(WORD));
	memcpy(hQuestRecord->pBits, pSrc, NUM_QUEST_WORDS * sizeof(WORD));
	if (!fSweep)
		return;
	for (i = 0; i < 41; i++)
	{
		BitManipClearBit(hQuestRecord->pBits, i * 16 + 13);
		BitManipClearBit(hQuestRecord->pBits, i * 16 + 14);
		if (BitManipTestBit(hQuestRecord->pBits, i * 16 + 1))
			BitManipSetBit(hQuestRecord->pBits, i * 16 + 15);
	}
}

void __stdcall QuestRecordCopyOut(PTQUESTBITARRAY hQuestRecord, void *pDst, WORD wBufSize, DWORD dwUnused)
{
#line 126
	D2ASSERT(wBufSize == NUM_QUEST_WORDS*sizeof(WORD));
	memcpy(pDst, hQuestRecord->pBits, NUM_QUEST_WORDS * sizeof(WORD));
}
