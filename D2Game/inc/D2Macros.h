#ifndef D2RE_D2MACROS_H
#define D2RE_D2MACROS_H

#include "Fog.imports.h"
#include "GameData.h"

#include <stdlib.h>
#include <string.h>

#ifndef D2_THIS_FILE
#error "D2_THIS_FILE must be defined per translation unit by the build (CPP-CONVENTIONS 2.3)"
#endif

#define FogAssert(pszExpr, pszFile, nLine)	ErrorManagerAssert(pszExpr, pszFile, nLine)

#define D2ASSERT(expr) \
	if (!(expr)) { FogAssert(#expr, D2_THIS_FILE, __LINE__); exit(-1); }

#define D2ASSERTMSG(expr, pszMessage) \
	if (!(expr)) { FogAssert(pszMessage, D2_THIS_FILE, __LINE__); exit(-1); }

#define D2WARN(expr) \
	if (!(expr)) ErrorManagerWarn(#expr, D2_THIS_FILE, __LINE__)
#define D2WARNMSG(pszMessage)	ErrorManagerWarn(pszMessage, D2_THIS_FILE, __LINE__)
#define D2FATAL(pszMessage) \
	{ ErrorManagerHalt(pszMessage, D2_THIS_FILE, __LINE__); exit(-1); }

#define D2ALLOC2(nSize)	ErrorManagerAlloc(nSize, D2_THIS_FILE, __LINE__, 0)
#define D2FREE2(p)		ErrorManagerFree(p, D2_THIS_FILE, __LINE__, 0)

#define D2ALLOCPOOL(pPool, nSize)	ErrorManagerPoolAlloc(pPool, nSize, D2_THIS_FILE, __LINE__, 0)
#define D2FREEPOOL(pPool, p)	ErrorManagerPoolFree(pPool, p, D2_THIS_FILE, __LINE__, 0)
#define D2REALLOCPOOL(pPool, p, nSize)	ErrorManagerPoolRealloc(pPool, p, nSize, D2_THIS_FILE, __LINE__, 0)


#define arrsize(a)		(sizeof(a) / sizeof((a)[0]))

#endif
