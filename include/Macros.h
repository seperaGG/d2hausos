#ifndef MACROS_H
#define MACROS_H

/* Asserts, warnings and allocations with file and line; D2_THIS_FILE is Blizzard's path of the file (the names of the macros are ours) */
#include <stdlib.h>
#include <string.h>
#include "Fog.h"

#define arrsize(a)		(sizeof(a) / sizeof((a)[0]))

#define D2ASSERT(expr) \
	if (!(expr)) { ErrorManagerAssert(#expr, D2_THIS_FILE, __LINE__); exit(-1); }
#define D2ASSERTMSG(expr, pszMessage) \
	if (!(expr)) { ErrorManagerAssert(pszMessage, D2_THIS_FILE, __LINE__); exit(-1); }
/* a function pointer that is called next; the text is the pointer alone, the same code in every module */
#define D2ASSERTCODE(pfn) \
	if (IsBadCodePtr((FARPROC)(pfn))) { ErrorManagerAssert(#pfn, D2_THIS_FILE, __LINE__); exit(-1); }
#define D2FATAL(pszMessage) \
	{ ErrorManagerHalt((pszMessage), D2_THIS_FILE, __LINE__); exit(-1); }
#define D2WARN(expr) \
	if (!(expr)) ErrorManagerWarn(#expr, D2_THIS_FILE, __LINE__)
#define D2WARNMSG(pszMessage)	ErrorManagerWarn((pszMessage), D2_THIS_FILE, __LINE__)

#define D2ALLOC2(nSize)	ErrorManagerAlloc((nSize), D2_THIS_FILE, __LINE__, 0)
#define D2FREE2(p)		ErrorManagerFree((p), D2_THIS_FILE, __LINE__, 0)
#define D2ALLOCPOOL(pPool, nSize)	ErrorManagerPoolAlloc((pPool), (nSize), D2_THIS_FILE, __LINE__, 0)
#define D2REALLOCPOOL(pPool, p, nSize)	ErrorManagerPoolRealloc((pPool), (p), (nSize), D2_THIS_FILE, __LINE__, 0)
#define D2FREEPOOL(pPool, p)	ErrorManagerPoolFree((pPool), (p), D2_THIS_FILE, __LINE__, 0)
#define D2ASYNCLOAD(pPool, pszFile, fAsync, dwOffset, nSize, pbBuffer, pCallback, nPriority) \
	AsyncDataLoad((pPool), (pszFile), (fAsync), (dwOffset), (nSize), (pbBuffer), (pCallback), (nPriority), D2_THIS_FILE, __LINE__)

#endif
