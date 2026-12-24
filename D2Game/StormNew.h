#ifndef D2RE_D2GAME_STORMNEW_H
#define D2RE_D2GAME_STORMNEW_H

#include "Storm.imports.h"

inline void __cdecl operator delete(void *pMemory)
{
	if (pMemory)
		SMemFree(pMemory, "delete", -1, 0);
}
inline void *__cdecl operator new(unsigned int nSize)
{
	return SMemAlloc(nSize, "new", -1, 0);
}

#endif
