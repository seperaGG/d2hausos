#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Multi\\Src\\D2MultiMisc.cpp"
#include "D2Multi.h"

static HINSTANCE sghInstance = 0;
static DWORD PLACEHOLDER_UnreferencedData_10028934[3] = {0};

static _STDINT sgtInterface =
	{
		ChatDlgRun,
};

extern "C" DWORD __fastcall D2LangOrdinal10007(void);

extern "C" BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	if (StrGetUseLanguage() == 9)
	{
		gatControls[112].nY = 130;
		gatControls[149].nY = 101;
		gatControls[114].nY = 130;
		gatControls[116].nY = 130;
		gatControls[98].nY = 130;
		gatControls[91].nY = 98;
		gatControls[54].nY = 101;
		gatControls[111].nY = 98;
		gatControls[97].nY = 98;
		gatControls[100].nY = 130;
		gatControls[56].nY = 182;
		gatControls[102].nY = 130;
		gatControls[55].nY = 130;
		gatControls[62].nY = 96;
		gatControls[67].nY = 337;
		gatControls[68].nY = 337;
		gatControls[80].nY = 375;
		gatControls[63].nY = 129;
		gatControls[64].nY = 183;
		gatControls[81].nY = 375;
		gatControls[65].nY = 238;
		gatControls[66].nY = 301;
		gatControls[82].nY = 375;
		gatControls[40].nY = 96;
		gatControls[43].nY = 205;
		gatControls[41].nY = 116;
		gatControls[42].nY = 116;
	}
	sghInstance = hInstance;
	return TRUE;
}

_STDINT *__cdecl QueryInterface(void)
{
	return &sgtInterface;
}

extern const char *const gpszD2MultiModuleName = "D2Multi";
