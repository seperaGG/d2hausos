#ifndef MATCH_D2MACROS_H
#define MATCH_D2MACROS_H

#include <stdlib.h>
#include <string.h>

#include "FogImports.h"
#include "GameData.h"

#ifndef D2_THIS_FILE
#error "D2_THIS_FILE must be defined per translation unit"
#define arrsize(a)		(sizeof(a) / sizeof((a)[0]))

#endif

#define FogAssert(pszExpr, pszFile, nLine)	ErrorManagerAssertRaw((pszExpr), (pszFile), (nLine))

#define D2ASSERT(expr) \
	if (!(expr)) { FogAssert(#expr, D2_THIS_FILE, __LINE__); exit(-1); }

#define D2FATAL(pszMessage) \
	{ ErrorManagerHaltRaw((pszMessage), D2_THIS_FILE, __LINE__); exit(-1); }

#define D2ALLOC2(nSize)	((void *)ErrorManagerAllocRaw((DWORD)(nSize), (DWORD)D2_THIS_FILE, __LINE__, 0))
#define D2FREE2(p)		ErrorManagerFreeRaw((DWORD)(p), (DWORD)D2_THIS_FILE, __LINE__, 0)

#define arrsize(a)		(sizeof(a) / sizeof((a)[0]))

#define D2ASSERTMSG(expr, pszMessage) \
	if (!(expr)) { FogAssert(pszMessage, D2_THIS_FILE, __LINE__); exit(-1); }
#define D2WARN(expr) \
	if (!(expr)) ErrorManagerWarnRaw(#expr, D2_THIS_FILE, __LINE__)
#define D2WARNMSG(pszMessage)	ErrorManagerWarnRaw((pszMessage), D2_THIS_FILE, __LINE__)
#define D2ALLOCPOOL(pPool, nSize)	((void *)ErrorManagerPoolAllocRaw((DWORD)(pPool), (DWORD)(nSize), (DWORD)D2_THIS_FILE, \
	__LINE__, 0))
#define D2FREEPOOL(pPool, p)	ErrorManagerPoolFreeRaw((DWORD)(pPool), (DWORD)(p), (DWORD)D2_THIS_FILE, __LINE__, 0)
#define D2ASYNCLOAD(pPool, pszFile, fAsync, dwOffset, nSize, pbBuffer, pCallback, nPriority) \
	((void *)(INT_PTR)AsyncDataLoadRaw((DWORD)(pPool), (DWORD)(pszFile), (DWORD)(fAsync), (DWORD)(dwOffset), \
	(DWORD)(nSize), (DWORD)(pbBuffer), (DWORD)(pCallback), (DWORD)(nPriority), (DWORD)D2_THIS_FILE, __LINE__))

#endif
