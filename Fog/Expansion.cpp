#include "FogLocal.h"
#include "Storm.h"
#include "FogLocalSafesock.h"

void __fastcall SafesockGetInstallPath(char *pszPath, DWORD dwSize);
DWORD __fastcall SafesockGetFileOption(void);

static BOOL sgfExpansionChecked = FALSE;
static BOOL sgfExpansion = FALSE;

static __inline BOOL ExpansionFileExists(const char *pszPath)
{
	return GetFileAttributesA(pszPath) != (DWORD)-1;
}

BOOL __fastcall FogIsExpansion(void)
{
	char szPath[MAX_PATH];
	BOOL fFound;

	if (!sgfExpansionChecked)
	{
		sgfExpansionChecked = TRUE;
		SafesockGetInstallPath(szPath, sizeof(szPath));
		SStrAppend(szPath, "d2exp.mpq", sizeof(szPath));
		fFound = ExpansionFileExists(szPath);
		if (!fFound)
		{
			SStrCopy(szPath, "d2exp.mpq", sizeof(szPath));
			fFound = ExpansionFileExists(szPath);
		}
		if (fFound || SafesockGetFileOption())
			sgfExpansion = TRUE;
	}
	return sgfExpansion;
}
