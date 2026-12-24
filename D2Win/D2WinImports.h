#ifndef MATCH_D2WIN_IMPORTS_H
#define MATCH_D2WIN_IMPORTS_H

#include <windows.h>
#include "Fog.h"
#include "Storm.h"
#include "D2gfx.h"

/* Intel's JPEG library 1.1 */
extern "C" __declspec(dllimport) int __stdcall ijlInit(struct D2WINJPEG *ptJpeg);
extern "C" __declspec(dllimport) int __stdcall ijlFree(struct D2WINJPEG *ptJpeg);
extern "C" __declspec(dllimport) int __stdcall ijlWrite(struct D2WINJPEG *ptJpeg, int eType);

#endif
