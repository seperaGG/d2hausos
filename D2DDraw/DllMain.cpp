#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2DDraw\\Src\\DllMain.cpp"
#include <windows.h>
#include "Storm.h"

extern const char *const gpszModuleName = "D2DDRAW.DLL";

extern "C" BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	return TRUE;
}

void __cdecl operator delete(void *pMemory)
{
	if (pMemory)
		SMemFree(pMemory, "delete", -1, 0);
}

void *__cdecl operator new(unsigned int nSize)
{
	return SMemAlloc(nSize, "new", -1, 0);
}
