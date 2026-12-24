#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Game\\GAME\\Task.cpp"
#include "../D2game.h"
#include "D2Macros.h"
#include "Linklist.h"
#include "Clients.h"
#include "Game.h"
#include "SCmd.h"
#include "Task.h"
#include "Event.h"

#define TASKQSLOTS		32
#define TASK_INTERVAL		40
#define TASK_EMPTYGAMETIME	300000
#define TASK_MESSAGETIMEOUT	1800

struct TASKQUEUE
{
 	DWORD		dwTaskQ;
 	int			nTasks;
 	LINK		tTasks;
 	LINK		tLink;
};
typedef struct TASKQUEUE TASKQUEUE;
typedef TASKQUEUE *TASKQUEUES[TASKQSLOTS];

#define TASKOF(ptLink)			CONTAINING_RECORD(ptLink, TASK, tLink)
#define TASKQUEUEOF(ptLink)		CONTAINING_RECORD(ptLink, TASKQUEUE, tLink)

struct TASKLOCK : CRITICAL_SECTION
{
	TASKLOCK();
	~TASKLOCK();
	void Enter() { EnterCriticalSection(this); }
	void Leave() { LeaveCriticalSection(this); }
};

static BOOL sgfPerfCounter;
static DWORD sgdwQueues;
static DWORD sgdwNumTasks;
static LARGE_INTEGER sgtPerfFrequency;
static LINK sgtQueues;
static TASKLOCK sgtTasksLock;
static TASKLOCK sgatQueueCritSect[TASKQSLOTS];
static TASKQUEUES sgaptQueue = { 0 };

static inline DWORD TaskGetTime(void)
{
	LARGE_INTEGER tCount;

	if (sgfPerfCounter)
	{
		QueryPerformanceCounter(&tCount);
		return (DWORD)(tCount.QuadPart * 1000 / sgtPerfFrequency.QuadPart);
	}
	return GetTickCount();
}

static inline void TaskQueueUnlock(TASKQUEUE *ptTaskQ)
{
	if (!ptTaskQ)
		return;
#line 86
	D2ASSERT(ptTaskQ->dwTaskQ < TASKQSLOTS);
	sgatQueueCritSect[ptTaskQ->dwTaskQ].Leave();
}

static inline void TaskQueueInsertTask(TASKQUEUE *ptQueue, TASK *ptTask, int nDelay)
{
	LINK *ptList;
	LINK *ptPrev;

	ptList = &ptQueue->tTasks;
	ptTask->dwTime += nDelay;
	for (ptPrev = ptList->ptPrev; ptPrev != ptList; ptPrev = ptPrev->ptPrev)
		if ((int)(TASKOF(ptPrev)->dwTime - ptTask->dwTime) <= 0)
			break;
	LinkListInsertAfter(ptPrev, &ptTask->tLink);
}

static inline void TaskQueueDropTask(DWORD nQueue)
{
	TASKQUEUE *ptQueue;
	TASKQUEUE *ptTaskQTail;
	LINK *ptTaskQTailLink;
	LINK *ptTaskBalanceLink;

	sgtTasksLock.Enter();
	ptQueue = sgaptQueue[nQueue & (TASKQSLOTS - 1)];
	if (ptQueue)
	{
		ptTaskQTailLink = LinkListGetTail(&sgtQueues);
#line 375
		D2ASSERT(ptTaskQTailLink);
		ptTaskQTail = TASKQUEUEOF(ptTaskQTailLink);
		if (ptTaskQTail->nTasks == ptQueue->nTasks + 1)
		{
#line 382
			D2ASSERT(ptTaskQTail->dwTaskQ < TASKQSLOTS);
			sgatQueueCritSect[ptTaskQTail->dwTaskQ].Enter();
			ptTaskBalanceLink = LinkListGetTail(&ptTaskQTail->tTasks);
#line 386
			D2ASSERT(ptTaskBalanceLink);
			LinkListUnlink(ptTaskBalanceLink);
			sgatQueueCritSect[ptTaskQTail->dwTaskQ].Leave();
			sgatQueueCritSect[ptQueue->dwTaskQ].Enter();
			TaskQueueInsertTask(ptQueue, TASKOF(ptTaskBalanceLink), 0);
			sgatQueueCritSect[ptQueue->dwTaskQ].Leave();
			ptTaskQTail->nTasks--;
			LinkListUnlink(ptTaskQTailLink);
			LinkListInsertHead(&sgtQueues, ptTaskQTailLink);
		}
		else
		{
			ptQueue->nTasks--;
			LinkListUnlink(&ptQueue->tLink);
			LinkListInsertHead(&sgtQueues, &ptQueue->tLink);
		}
	}
	sgdwNumTasks--;
	sgtTasksLock.Leave();
}

void __cdecl TaskInitTimer(void)
{
	sgfPerfCounter = QueryPerformanceFrequency(&sgtPerfFrequency);
}

void __cdecl TaskFreeQueues(void)
{
	int i;

	sgtTasksLock.Enter();
	for (i = 0; i < arrsize(sgaptQueue); i++)
	{
		sgatQueueCritSect[i].Enter();
		if (sgaptQueue[i])
		{
			LinkListUnlink(&sgaptQueue[i]->tLink);
#line 446
			D2FREEPOOL(NULL, sgaptQueue[i]);
			sgaptQueue[i] = NULL;
		}
		sgatQueueCritSect[i].Leave();
	}
	sgdwQueues = 0;
	sgdwNumTasks = 0;
	sgtTasksLock.Leave();
}

extern void TaskQueueTakeShare(TASKQUEUE *ptNew);
__inline void TaskQueueTakeShare(TASKQUEUE *ptNew)
{
	TASKQUEUE *ptTaskQBalance;
	LINK *ptList;
	LINK *ptQueueLink;
	LINK *ptLast;
	LINK *ptCut;
	LINK *ptMove;
	LINK *ptNextMove;
	LINK *ptPrev;
	DWORD nPerQueue;
	int nExtra;
	int nSkip;

	nPerQueue = sgdwNumTasks / sgdwQueues;
	nExtra = sgdwNumTasks % sgdwQueues;
	nExtra = (sgdwQueues - 1 < TASKQSLOTS ? sgdwQueues - 1 : TASKQSLOTS) - nExtra;
	ptList = &ptNew->tTasks;
	for (ptQueueLink = sgtQueues.ptNext; ptQueueLink != &sgtQueues; ptQueueLink = ptQueueLink->ptNext)
	{
		ptTaskQBalance = TASKQUEUEOF(ptQueueLink);
		nSkip = ptTaskQBalance->nTasks - !(nPerQueue + (--nExtra >= 0));
#line 131
		D2ASSERT(ptTaskQBalance->dwTaskQ < TASKQSLOTS);
		sgatQueueCritSect[ptTaskQBalance->dwTaskQ].Enter();
		ptLast = ptTaskQBalance->tTasks.ptPrev;
		ptCut = ptLast;
		while (nSkip-- && ptCut != &ptTaskQBalance->tTasks)
			ptCut = ptCut->ptNext;
		ptMove = ptCut->ptNext;
		ptCut->ptNext = &ptTaskQBalance->tTasks;
		ptTaskQBalance->tTasks.ptPrev = ptCut;
#line 148
		D2ASSERT(ptTaskQBalance->dwTaskQ < TASKQSLOTS);
		sgatQueueCritSect[ptTaskQBalance->dwTaskQ].Leave();
		if (ptMove == &ptTaskQBalance->tTasks)
			continue;
		ptLast->ptNext = NULL;
		for (ptPrev = ptList->ptPrev; ptPrev != ptList; ptPrev = ptPrev->ptPrev)
			if ((int)(TASKOF(ptMove)->dwTime - TASKOF(ptPrev)->dwTime) >= 0)
				break;
		for (;;)
		{
			if (ptPrev->ptNext == ptList)
			{
				ptMove->ptPrev = ptPrev;
				ptLast->ptNext = ptList;
				ptPrev->ptNext = ptMove;
				ptList->ptPrev = ptLast;
				break;
			}
			ptNextMove = ptMove->ptNext;
			LinkListInsertAfter(ptPrev, ptMove);
			if (!ptNextMove)
				break;
			ptPrev = ptMove;
			ptMove = ptNextMove;
			while (ptPrev->ptNext != ptList && (int)(TASKOF(ptMove)->dwTime - TASKOF(ptPrev->ptNext)->dwTime) > 0)
				ptPrev = ptPrev->ptNext;
		}
	}
	LinkListInsertHead(&sgtQueues, &ptNew->tLink);
}

int __fastcall TaskCreateQueue(void)
{
	DWORD nIndex;
	TASKQUEUE *ptNew;

	sgtTasksLock.Enter();
	if (!sgtQueues.ptPrev)
		LinkListInit(&sgtQueues);
	nIndex = sgdwQueues & (TASKQSLOTS - 1);
	sgdwQueues++;
	sgatQueueCritSect[nIndex].Enter();
	if (!sgaptQueue[nIndex])
	{
#line 479
		ptNew = (TASKQUEUE *)D2ALLOCPOOL(NULL, sizeof(TASKQUEUE));
		ptNew->dwTaskQ = nIndex;
		ptNew->nTasks = 0;
		LinkListInit(&ptNew->tTasks);
		sgaptQueue[nIndex] = ptNew;
		TaskQueueTakeShare(ptNew);
	}
	sgatQueueCritSect[nIndex].Leave();
	sgtTasksLock.Leave();
	return nIndex;
}

BOOL __fastcall TaskQueueGame(TASK *ptTask, DWORD eType, DWORD dwGameId)
{
	BOOL fQueued;
	LINK *ptQueueLink;
	TASKQUEUE *ptQueue;

	fQueued = FALSE;
	ptTask->dwTime = TaskGetTime();
	ptTask->eType = eType;
	ptTask->dwGameId = dwGameId;
	sgtTasksLock.Enter();
	if (!sgtQueues.ptPrev)
		LinkListInit(&sgtQueues);
	else
	{
		ptQueueLink = LinkListGetHead(&sgtQueues);
		if (ptQueueLink)
		{
			ptQueue = TASKQUEUEOF(ptQueueLink);
			sgatQueueCritSect[ptQueue->dwTaskQ].Enter();
			LinkListInsertHead(&ptQueue->tTasks, &ptTask->tLink);
			sgatQueueCritSect[ptQueue->dwTaskQ].Leave();
			ptQueue->nTasks++;
			sgdwNumTasks++;
			LinkListUnlink(ptQueueLink);
			LinkListInsertTail(&sgtQueues, ptQueueLink);
			fQueued = TRUE;
		}
	}
	sgtTasksLock.Leave();
	return fQueued;
}

int __fastcall TaskGetDue(DWORD nQueueRaw, TASK **pptTask)
{
	int nWait;
	DWORD nQueue;
	TASKQUEUE *ptQueue;
	LINK *ptLink;
	TASK *ptTask;

	nQueue = nQueueRaw & (TASKQSLOTS - 1);
	nWait = 100;
	*pptTask = NULL;
	sgatQueueCritSect[nQueue].Enter();
	ptQueue = sgaptQueue[nQueue];
	if (!ptQueue)
		sgatQueueCritSect[nQueue].Leave();
	else
	{
		ptLink = LinkListGetHead(&ptQueue->tTasks);
		if (ptLink)
		{
			ptTask = TASKOF(ptLink);
			nWait = ptTask->dwTime - TaskGetTime();
			if (nWait <= 0)
			{
				LinkListUnlink(ptLink);
				*pptTask = ptTask;
			}
		}
		TaskQueueUnlock(ptQueue);
	}
	return nWait;
}

int __fastcall TaskGetWait(DWORD nQueueRaw)
{
	int nWait;
	DWORD nQueue;
	TASKQUEUE *ptQueue;
	LINK *ptLink;

	nQueue = nQueueRaw & (TASKQSLOTS - 1);
	nWait = 100;
	sgatQueueCritSect[nQueue].Enter();
	ptQueue = sgaptQueue[nQueue];
	if (!ptQueue)
		sgatQueueCritSect[nQueue].Leave();
	else
	{
		ptLink = LinkListGetHead(&ptQueue->tTasks);
		if (ptLink)
			nWait = TASKOF(ptLink)->dwTime - TaskGetTime();
		TaskQueueUnlock(ptQueue);
	}
	return nWait;
}

extern BOOL TaskGameIsExpired(GAME *ptGame);
__inline BOOL TaskGameIsExpired(GAME *ptGame)
{
	BOOL fExpired;
	DWORD dwNow;

	fExpired = FALSE;
	dwNow = GetTickCount();
	if (!ptGame->nNumClients)
	{
		if (!ptGame->dwEmptyTick)
			ptGame->dwEmptyTick = dwNow;
		if (dwNow - ptGame->dwEmptyTick > TASK_EMPTYGAMETIME || (ptGame->nFrame > 1500 && ptGame->nFrame < 7500))
			fExpired = TRUE;
	}
	else
		ptGame->dwEmptyTick = 0;
	return fExpired;
}

extern TASKQUEUE *TaskQueueLock(DWORD nQueue);
__inline TASKQUEUE *TaskQueueLock(DWORD nQueue)
{
	DWORD nIndex;
	TASKQUEUE *ptQueue;

	nIndex = nQueue & (TASKQSLOTS - 1);
	sgatQueueCritSect[nIndex].Enter();
	ptQueue = sgaptQueue[nIndex];
	if (!ptQueue)
		sgatQueueCritSect[nIndex].Leave();
	return ptQueue;
}

extern void TaskQueueRequeue(DWORD nQueue, TASK *ptTask, int nDelay);
__inline void TaskQueueRequeue(DWORD nQueue, TASK *ptTask, int nDelay)
{
	TASKQUEUE *ptQueue;

	ptQueue = TaskQueueLock(nQueue);
	if (!ptQueue)
		return;
	TaskQueueInsertTask(ptQueue, ptTask, nDelay);
	TaskQueueUnlock(ptQueue);
}

static inline BOOL TaskGameCloseExpired(DWORD nQueue, TASK *ptTask, GAME *ptGame, DWORD dwGameId)
{
	if (TaskGameIsExpired(ptGame))
	{
		GameLog(5, "[SERVER]  Deleting game from sSrvTaskProcessGame(), empty game");
		GameUnlock(ptGame);
		GameClose(dwGameId);
		return TRUE;
	}
	GameUnlock(ptGame);
	TaskQueueRequeue(nQueue, ptTask, TASK_INTERVAL);
	return FALSE;
}

static inline void TaskRunGameFrame(DWORD nQueue, TASK *ptTask)
{
	DWORD dwGameId;
	GAME *ptGame;
	CLIENT *ptClient;
	CLIENT *ptNext;
	DWORD dwNow;

	dwGameId = ptTask->dwGameId;
	ptGame = GameLockByHandle(dwGameId);
	if (!ptGame)
		return;
	GameUpdate(ptGame);
	GameSendAllClientUpdates(ptGame, 0);
	dwNow = AsyncDataGetTime();
	if (dwNow - ptGame->dwMessageTick > TASK_MESSAGETIMEOUT)
	{
		for (ptClient = ptGame->ptClientList; ptClient; ptClient = ptNext)
		{
			ptNext = ptClient->ptNextInGame;
			SCmdSendSysGameEnd(ptClient->dwClientId);
			SCmdSendPumpEndNow(ptClient->dwClientId);
			ClientsRemove(ptGame, ptClient->dwClientId, FALSE);
		}
		GameLog(5, "[SERVER]  Deleting game from sSrvTaskProcessGame(), I/O timeout");
		GameUnlock(ptGame);
		GameClose(dwGameId);
	}
	else if (!TaskGameCloseExpired(nQueue, ptTask, ptGame, dwGameId))
		return;
	TaskQueueDropTask(nQueue);
}

void __fastcall TaskProcessGame(DWORD nQueue, TASK *ptTask)
{
#line 589
	D2ASSERT(ptTask->eType == TASK_PROCESSGAME);
	TaskRunGameFrame(nQueue, ptTask);
}

TASKLOCK::TASKLOCK()
{
	InitializeCriticalSection(this);
}

TASKLOCK::~TASKLOCK()
{
	DeleteCriticalSection(this);
}
