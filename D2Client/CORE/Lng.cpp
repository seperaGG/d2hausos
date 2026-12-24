#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\CORE\\Lng.cpp"
#include "D2Client.h"
#include "D2Macros.h"

HINSTANCE sghInstance = {0};
HACCEL sghLngAccel = {0};
char sgszLngFile[260] = {0};
HINSTANCE sghLNGInstance = {0};

BOOL __stdcall LngLoadString(DWORD dwId, char *pszBuffer, int nSize);

extern "C" BOOL __stdcall DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved);

BOOL __stdcall DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	sghInstance = hInstance;
	return TRUE;
}

static int __fastcall ClientRun(INIT_PARAMS *ptParams);

static const char *const sgpszLngDefault = "D2.LNG";
static const char *const sgpszLngNoManager = "Unable to start LNG manager.";
static const char *const sgpszLngError = "Stupid Lng.cpp error.";

_CLIENTINT sgtInterface =
	{
		ClientRun,
};

_CLIENTINT *__fastcall QueryInterface(void)
{
	return &sgtInterface;
}

static int __fastcall ClientRun(INIT_PARAMS *ptParams)
{
	return ClientMain(sghInstance, ptParams);
}

BOOL __fastcall LngCmdLine(void)
{
	SCmdRegisterArgument(131072, -1, "lng", sgszLngFile, 260, 0, 0, 0);
	return TRUE;
}

BOOL __fastcall LngInit(void)
{
	if (sgszLngFile[0])
	{
		sghLNGInstance = LoadLibraryExA(sgszLngFile, NULL, LOAD_LIBRARY_AS_DATAFILE);
		SRegSaveString("Diablo II", "LNG File", 0, sgszLngFile);
	}
	if (!sghLNGInstance)
	{
		if (SRegLoadString("Diablo II", "LNG File", 0, sgszLngFile, 260))
			sghLNGInstance = LoadLibraryExA(sgszLngFile, NULL, LOAD_LIBRARY_AS_DATAFILE);
		if (!sghLNGInstance)
		{
			sghLNGInstance = LoadLibraryExA(sgpszLngDefault, NULL, LOAD_LIBRARY_AS_DATAFILE);
			if (!sghLNGInstance)
			{
				if (FaultOkCancelBox(sgpszLngNoManager))
				{
					sgfBreakpointRaised = TRUE;
					D2_BREAKPOINT();
					sgfBreakpointRaised = FALSE;
				}
				return FALSE;
			}
		}
	}
	sghLngAccel = LoadAcceleratorsA(sghLNGInstance, MAKEINTRESOURCEA(100));
	SErrAddMessageSource(4095, sghLNGInstance, 0);
	FaultAddMessageSource(LngLoadString);
	return TRUE;
}

void __fastcall LngFree(void)
{
	if (sghLNGInstance)
		FreeLibrary(sghLNGInstance);
	sghLNGInstance = NULL;
	sghLngAccel = NULL;
}

BOOL __stdcall LngLoadString(DWORD dwId, char *pszBuffer, int nSize)
{
#line 129
	D2ASSERT(sghLNGInstance);
	if (!SErrGetErrorStr(dwId, pszBuffer, nSize))
	{
		lstrcpynA(pszBuffer, sgpszLngError, nSize);
		return FALSE;
	}
	return TRUE;
}
