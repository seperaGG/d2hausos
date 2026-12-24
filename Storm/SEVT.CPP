#define D2_THIS_FILE "C:\\Projects\\Diablo2\\3rdParty\\STORM\\SOURCE\\SEVT.CPP"
#include "Storm.h"
#include "StormTpl.h"

struct BREAKCMD : TSLinkedNode<BREAKCMD>
{
	void		*pData;
};

struct EVTHANDLER
{
	DWORD			dwId;
	DWORD			dwSequence;
	PFNEVTHANDLER	pfnHandler;
	EVTHANDLER		*ptNext;
};

struct EVTTABLE
{
	EVTHANDLER		**pptBuckets;
	DWORD			dwNumBuckets;
	DWORD			dwCount;
	EVTTABLE		*ptBelow;
};

struct EVTTYPE
{
	DWORD			dwType;
	DWORD			dwSubtype;
	DWORD			dwSequence;
	EVTTABLE		*ptTable;
	EVTTYPE			*ptNext;
};

static BOOL sgfEvtChanged = FALSE;
static LONG sglEvtDepth = 0;
static EVTTYPE **sgpptEvtTypes = NULL;
static DWORD sgdwEvtSize = 0;
static DWORD sgdwEvtCount = 0;

static void __fastcall SEvtFreeTable(EVTTABLE *ptTable);
static void __fastcall SEvtCopyTable(EVTTABLE *ptDest, EVTTABLE *ptSource);

static inline EVTTYPE *SEvtFindType(DWORD dwType, DWORD dwSubtype)
{
	EVTTYPE *ptType;

	if (!sgpptEvtTypes || !sgdwEvtSize)
		return NULL;
	for (ptType = sgpptEvtTypes[(dwType ^ dwSubtype) & (sgdwEvtSize - 1)]; ptType; ptType = ptType->ptNext)
		if (ptType->dwType == dwType && ptType->dwSubtype == dwSubtype)
			break;
	return ptType;
}

static inline DWORD SEvtGrowSize(DWORD dwUsed)
{
	DWORD dwSize = 1;

	while (dwSize <= (dwUsed + 1) << 1)
		dwSize <<= 1;
	return dwSize;
}

static TSList<BREAKCMD, TSGetLink<BREAKCMD> > sgtEvtBreakRecs;

struct CStormCrit : CRITICAL_SECTION
{
	CStormCrit() { InitializeCriticalSection(this); }
	~CStormCrit() { DeleteCriticalSection(this); }
	void Enter() { EnterCriticalSection(this); }
	void Leave() { LeaveCriticalSection(this); }
};

static CStormCrit sgEvtCrit;

BOOL __stdcall SEvtBreakHandlerChain(void *pData)
{
	BREAKCMD *ptBreak;

	sgEvtCrit.Enter();
	ptBreak = sgtEvtBreakRecs.NewNode(LINK_BEFORE, 0, 0);
	ptBreak->pData = pData;
	sgEvtCrit.Leave();
	return TRUE;
}

BOOL __fastcall SEvtDestroy(void)
{
	DWORD dwBucket;
	EVTTYPE *ptType;
	EVTTABLE *ptTable;

	sgEvtCrit.Enter();
	for (dwBucket = 0; dwBucket < sgdwEvtSize; dwBucket++)
	{
		while ((ptType = sgpptEvtTypes[dwBucket]) != NULL)
		{
			while ((ptTable = ptType->ptTable) != NULL)
			{
				ptType->ptTable = ptTable->ptBelow;
				SEvtFreeTable(ptTable);
			}
			sgpptEvtTypes[dwBucket] = ptType->ptNext;
			delete ptType;
		}
	}
	delete sgpptEvtTypes;
	sgpptEvtTypes = NULL;
	sgdwEvtSize = 0;
	sgdwEvtCount = 0;
	sgfEvtChanged = TRUE;
	sgEvtCrit.Leave();
	return TRUE;
}

static void __fastcall SEvtFreeTable(EVTTABLE *ptTable)
{
	DWORD dwBucket;
	EVTHANDLER *ptHandler;

	for (dwBucket = 0; dwBucket < ptTable->dwNumBuckets; dwBucket++)
	{
		while ((ptHandler = ptTable->pptBuckets[dwBucket]) != NULL)
		{
			ptTable->pptBuckets[dwBucket] = ptHandler->ptNext;
			delete ptHandler;
		}
	}
#line 88
	SMemFree(ptTable->pptBuckets, D2_THIS_FILE, __LINE__, 0);
	delete ptTable;
}

BOOL __stdcall SEvtDispatch(DWORD dwType, DWORD dwSubtype, DWORD dwId, void *pData)
{
	BOOL fHandled;
	DWORD dwSeq;
	EVTHANDLER *ptNext;
	PFNEVTHANDLER pfnHandler;
	BOOL fBreak;
	EVTTYPE *ptType;
	EVTTABLE *ptTable;

	InterlockedIncrement(&sglEvtDepth);
	fHandled = FALSE;
	ptNext = NULL;
	dwSeq = 0xFFFFFFFF;
	do
	{
		sgEvtCrit.Enter();

		fBreak = FALSE;
		STORM_ITERATE(BREAKCMD, sgtEvtBreakRecs, ptBreak)
			if (ptBreak->pData == pData)
			{
				fBreak = TRUE;
				--ptIterateDelete;
				continue;
			}
		if (fBreak)
		{
			sgEvtCrit.Leave();
			break;
		}

		if (!ptNext || sgfEvtChanged)
		{
			ptNext = NULL;
			ptType = SEvtFindType(dwType, dwSubtype);
			if (ptType)
			{
				ptTable = ptType->ptTable;
				if (ptTable->pptBuckets && ptTable->dwNumBuckets)
				{
					for (ptNext = ptTable->pptBuckets[dwId & (ptTable->dwNumBuckets - 1)]; ptNext; ptNext = ptNext->ptNext)
					{
						if (ptNext->dwId == dwId && ptNext->dwSequence < dwSeq)
							break;
					}
					if (sglEvtDepth == 1)
						sgfEvtChanged = FALSE;
				}
			}
		}
		pfnHandler = NULL;
		if (ptNext)
		{
			dwSeq = ptNext->dwSequence;
			pfnHandler = ptNext->pfnHandler;
			do
				ptNext = ptNext->ptNext;
			while (ptNext && ptNext->dwId != dwId);
		}
		sgEvtCrit.Leave();
		if (pfnHandler)
		{
			fHandled = TRUE;
			pfnHandler(pData);
		}
	}
	while (ptNext);
	InterlockedDecrement(&sglEvtDepth);

	if ((INT_PTR)sgtEvtBreakRecs.m_terminator.m_next > 0)
	{
		sgEvtCrit.Enter();
		STORM_ITERATE(BREAKCMD, sgtEvtBreakRecs, ptBreak)
			if (ptBreak->pData == pData)
				STORM_ITERATE_DELETE
		sgEvtCrit.Leave();
	}
	return fHandled;
}

BOOL __stdcall SEvtPopState(DWORD dwType, DWORD dwSubtype)
{
	BOOL fResult;
	EVTTYPE *ptType;
	EVTTABLE *ptBelow;

	fResult = FALSE;
	sgEvtCrit.Enter();
	ptType = SEvtFindType(dwType, dwSubtype);
	if (ptType)
	{
		ptBelow = ptType->ptTable->ptBelow;
		if (ptBelow)
		{
			SEvtFreeTable(ptType->ptTable);
			ptType->ptTable = ptBelow;
		}
		else
			fResult = SEvtUnregisterType(dwType, dwSubtype);
	}
	sgfEvtChanged = TRUE;
	sgEvtCrit.Leave();
	return fResult;
}

BOOL __stdcall SEvtPushState(DWORD dwType, DWORD dwSubtype)
{
	BOOL fResult;
	EVTTYPE *ptType;
	EVTTABLE *ptTable;

	fResult = FALSE;
	sgEvtCrit.Enter();
	ptType = SEvtFindType(dwType, dwSubtype);
	if (ptType)
	{
#line 282
		ptTable = (EVTTABLE *)SMemAlloc(sizeof(EVTTABLE), D2_THIS_FILE, __LINE__, 0);
		SEvtCopyTable(ptTable, ptType->ptTable);
		ptTable->ptBelow = ptType->ptTable;
		ptType->ptTable = ptTable;
		fResult = TRUE;
		sgfEvtChanged = TRUE;
	}
	sgEvtCrit.Leave();
	return fResult;
}

static void __fastcall SEvtCopyTable(EVTTABLE *ptDest, EVTTABLE *ptSource)
{
	DWORD dwBucket;
	EVTHANDLER **pptLink;
	EVTHANDLER *ptHandler;

	ptDest->dwNumBuckets = ptSource->dwNumBuckets;
	ptDest->dwCount = ptSource->dwCount;
#line 62
	ptDest->pptBuckets = (EVTHANDLER **)SMemAlloc(ptDest->dwNumBuckets * 4, D2_THIS_FILE, __LINE__, 0);
	for (dwBucket = 0; dwBucket < ptSource->dwNumBuckets; dwBucket++)
	{
		ptHandler = ptSource->pptBuckets[dwBucket];
		pptLink = &ptDest->pptBuckets[dwBucket];
		for (; ptHandler; ptHandler = ptHandler->ptNext)
		{
#line 69
			*pptLink = (EVTHANDLER *)SMemAlloc(sizeof(EVTHANDLER), D2_THIS_FILE, __LINE__, 0);
			SMemCopy(*pptLink, ptHandler, sizeof(EVTHANDLER));
			pptLink = &(*pptLink)->ptNext;
		}
		*pptLink = NULL;
	}
}

BOOL __stdcall SEvtRegisterHandler(DWORD dwType, DWORD dwSubtype, DWORD dwId, DWORD dwFlags, PFNEVTHANDLER pfnHandler)
{
	EVTTYPE *ptType;
	EVTTYPE *ptTypeNext;
	EVTTYPE **pptTypes;
	EVTHANDLER *ptHandler;
	EVTHANDLER *ptHandlerNext;
	EVTHANDLER **pptBuckets;
	EVTHANDLER ***ppptTails;
	DWORD dwSize;
	DWORD dwBuckets;
	DWORD dwBucket;
	DWORD dwIndex;
	DWORD dwTail;
	DWORD dwOldBucket;
	DWORD dwNewBucket;
	DWORD dwTypeBucket;
	EVTTYPE *ptEntry;
	EVTTYPE *ptNewType;

	VALIDATEBEGIN;
	VALIDATE(pfnHandler);
	VALIDATE(!dwFlags);
	VALIDATEEND;
	sgEvtCrit.Enter();
	ptType = SEvtFindType(dwType, dwSubtype);
	if (!ptType)
	{
		if (sgdwEvtCount >= sgdwEvtSize / 2)
		{
			dwSize = SEvtGrowSize(sgdwEvtCount);
#line 320
			pptTypes = (EVTTYPE **)SMemAlloc(dwSize * sizeof(EVTTYPE *), D2_THIS_FILE, __LINE__, 8);
			if (sgpptEvtTypes && sgdwEvtSize)
			{
				for (dwBucket = 0; dwBucket < sgdwEvtSize; dwBucket++)
				{
					for (ptEntry = sgpptEvtTypes[dwBucket]; ptEntry; ptEntry = ptTypeNext)
					{
						ptTypeNext = ptEntry->ptNext;
						dwIndex = (ptEntry->dwType ^ ptEntry->dwSubtype) & (dwSize - 1);
						ptEntry->ptNext = pptTypes[dwIndex];
						pptTypes[dwIndex] = ptEntry;
					}
				}
			}
			if (sgpptEvtTypes)
			{
#line 337
				SMemFree(sgpptEvtTypes, D2_THIS_FILE, __LINE__, 0);
			}
			sgpptEvtTypes = pptTypes;
			sgdwEvtSize = dwSize;
		}
		dwTypeBucket = (dwType ^ dwSubtype) & (sgdwEvtSize - 1);
#line 346
		ptNewType = (EVTTYPE *)SMemAlloc(sizeof(EVTTYPE), D2_THIS_FILE, __LINE__, 8);
		ptNewType->dwType = dwType;
		ptNewType->dwSubtype = dwSubtype;
#line 349
		ptNewType->ptTable = (EVTTABLE *)SMemAlloc(sizeof(EVTTABLE), D2_THIS_FILE, __LINE__, 8);
		ptNewType->ptNext = sgpptEvtTypes[dwTypeBucket];
		sgpptEvtTypes[dwTypeBucket] = ptNewType;
		sgdwEvtCount++;
		ptType = sgpptEvtTypes[dwTypeBucket];
	}

	if (ptType->ptTable->dwCount >= ptType->ptTable->dwNumBuckets / 2)
	{
		dwBuckets = SEvtGrowSize(ptType->ptTable->dwNumBuckets);
#line 363
		pptBuckets = (EVTHANDLER **)SMemAlloc(dwBuckets * sizeof(EVTHANDLER *), D2_THIS_FILE, __LINE__, 8);
#line 364
		ppptTails = (EVTHANDLER ***)SMemAlloc(dwBuckets * sizeof(EVTHANDLER **), D2_THIS_FILE, __LINE__, 8);
		for (dwTail = 0; dwTail < dwBuckets; dwTail++)
			ppptTails[dwTail] = &pptBuckets[dwTail];
		if (ptType->ptTable->pptBuckets && ptType->ptTable->dwNumBuckets)
		{
			for (dwOldBucket = 0; dwOldBucket < ptType->ptTable->dwNumBuckets; dwOldBucket++)
			{
				for (ptHandler = ptType->ptTable->pptBuckets[dwOldBucket]; ptHandler; ptHandler = ptHandlerNext)
				{
					dwNewBucket = ptHandler->dwId & (dwBuckets - 1);
					ptHandlerNext = ptHandler->ptNext;
					ptHandler->ptNext = NULL;
					*ppptTails[dwNewBucket] = ptHandler;
					ppptTails[dwNewBucket] = &ptHandler->ptNext;
				}
			}
		}
#line 383
		SMemFree(ppptTails, D2_THIS_FILE, __LINE__, 0);
		if (ptType->ptTable->pptBuckets)
		{
#line 385
			SMemFree(ptType->ptTable->pptBuckets, D2_THIS_FILE, __LINE__, 0);
		}
		ptType->ptTable->pptBuckets = pptBuckets;
		ptType->ptTable->dwNumBuckets = dwBuckets;
	}

	dwIndex = dwId & (ptType->ptTable->dwNumBuckets - 1);
#line 394
	ptHandler = (EVTHANDLER *)SMemAlloc(sizeof(EVTHANDLER), D2_THIS_FILE, __LINE__, 8);
	ptHandler->dwId = dwId;
	ptHandler->dwSequence = ++ptType->dwSequence;
	ptHandler->pfnHandler = pfnHandler;
	ptHandler->ptNext = ptType->ptTable->pptBuckets[dwIndex];
	ptType->ptTable->pptBuckets[dwIndex] = ptHandler;
	ptType->ptTable->dwCount++;
	sgfEvtChanged = TRUE;
	sgEvtCrit.Leave();
	return TRUE;
}

BOOL __stdcall SEvtUnregisterHandler(DWORD dwType, DWORD dwSubtype, DWORD dwId, PFNEVTHANDLER pfnHandler)
{
	BOOL fResult;
	EVTTYPE *ptType;
	EVTHANDLER **pptLink;
	EVTHANDLER *ptHandler;

	fResult = FALSE;
	sgEvtCrit.Enter();
	for (BOOL fOnce = TRUE; fOnce; fOnce = FALSE)
	{
		ptType = SEvtFindType(dwType, dwSubtype);
		if (!ptType)
			break;
		if (!ptType->ptTable->pptBuckets || !ptType->ptTable->dwNumBuckets)
			break;
		pptLink = &ptType->ptTable->pptBuckets[dwId & (ptType->ptTable->dwNumBuckets - 1)];
		while ((ptHandler = *pptLink) != NULL)
		{
			if (ptHandler->dwId == dwId && (!pfnHandler || ptHandler->pfnHandler == pfnHandler))
			{
				*pptLink = ptHandler->ptNext;
				delete ptHandler;
				sgfEvtChanged = TRUE;
				fResult = TRUE;
				ptType->ptTable->dwCount--;
			}
			else
				pptLink = &ptHandler->ptNext;
		}
	}
	sgEvtCrit.Leave();
	return fResult;
}

BOOL __stdcall SEvtUnregisterType(DWORD dwType, DWORD dwSubtype)
{
	BOOL fResult;
	EVTTYPE *ptType;
	EVTTYPE **pptLink;
	EVTTYPE *ptCur;
	EVTTABLE *ptTable;
	DWORD dwIndex;

	fResult = FALSE;
	sgEvtCrit.Enter();
	for (BOOL fOnce = TRUE; fOnce; fOnce = FALSE)
	{
		ptType = SEvtFindType(dwType, dwSubtype);
		if (!ptType)
			break;
		while ((ptTable = ptType->ptTable) != NULL)
		{
			ptType->ptTable = ptTable->ptBelow;
			SEvtFreeTable(ptTable);
		}
		dwIndex = (dwType ^ dwSubtype) & (sgdwEvtSize - 1);
		pptLink = &sgpptEvtTypes[dwIndex];
		while ((ptCur = *pptLink) != NULL)
		{
			if (ptCur == ptType)
			{
				*pptLink = ptCur->ptNext;
				delete ptCur;
				sgdwEvtCount--;
			}
			else
				pptLink = &ptCur->ptNext;
		}
		fResult = TRUE;
		sgfEvtChanged = TRUE;
	}
	sgEvtCrit.Leave();
	return fResult;
}
