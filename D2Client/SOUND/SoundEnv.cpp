#define D2_THIS_FILE "C:\\Projects\\D2106\\Source\\D2Client\\Sound\\SoundEnv.cpp"
#include "D2Client.h"
#include "D2Macros.h"

DWORD sgdwSoundEnv10145ed0 = 0;
DWORD sgdwSoundEnv10145ed4 = 0;
DWORD sgdwSoundEnv10145ed8 = 0;
DWORD sgdwSoundEnv10145edc = 0;
DWORD sgdwSoundEnv10145ee0 = 0;
DWORD sgdwSoundEnv10145ee4 = 0;
DWORD sgdwSoundEnv10145ee8 = 0;
DWORD sgdwSoundEnv10145eec = 0;

typedef long double SOUNDENVX87;

void __fastcall SoundEnvReset(void)
{
	sgdwSoundEnv10145ed0 = 0;
	sgdwSoundEnv10145ee4 = 0;
	sgdwSoundEnv10145ee8 = 0;
	sgdwSoundEnv10145eec = 0;
	if (sgdwSoundEnv10145ed4)
	{
		SoundInstStopByHandle(sgdwSoundEnv10145ed4);
		sgdwSoundEnv10145ed4 = 0;
	}
	sgdwSoundEnv10145edc = 0;
	if (sgdwSoundEnv10145ed8)
	{
		SoundInstStopByHandle(sgdwSoundEnv10145ed8);
		sgdwSoundEnv10145ed8 = 0;
	}
	sgdwSoundEnv10145ee0 = 0;
}

static inline BYTE SoundEnvIsRaining(void)
{
	UNIT *hUnit;

	hUnit = UnitGetPlayer();
#line 50
	D2ASSERT(hUnit);
	return LvlTblsGetRain(D2CommonDungeonRoomGetLevelId(UnitGetPathRoom(hUnit)));
}

static inline float SoundEnvGetRainStrength(void)
{
	if (!SoundEnvIsRaining())
		return 0.0f;
	return EnvGetRainStrength();
}

static inline void SoundEnvHoldMaterial(int nMaterial)
{
	int nSound;
	int i;

	if (!nMaterial)
		return;
	nSound = nMaterial * 4 + 2125;
	for (i = 0; i < 3; i++)
	{
		SoundHdrChangeRefCount(nSound + i * 40, 1);
		SoundHdrChangeRefCount(nSound + i * 40 + 20, 1);
	}
}

void __fastcall SoundEnvUpdate(DWORD dwTick)
{
	DWORD dwLevel;
	BOOL fNight;
	DWORD dwSound;
	DWORD dwSpot;
	int nRain;
	DWORD dwRainSound;
	DWORD eSoundEnviron;
	SOUNDENVIRON *ptEnviron;
	BOOL fCross;
	int nNow;
	int nStep;
	int nY;
	int nX;
	int nGroup;
	int nGroup2;
	DWORD dwInst;
	int nSound;

	if (!SoundChanGetActive())
		return;
	dwLevel = SoundHdrGetPlayerLevelId();
	if (!dwLevel)
		return;
	dwSound = 0;
	dwSpot = 0;
	nRain = 0;
	fNight = FALSE;
	nNow = EnvGetCycle(ghAct);
	if (nNow < 1 || nNow > 3)
		fNight = TRUE;
	eSoundEnviron = SoundHdrGetPlayerSoundEnv();
	ptEnviron = SoundHdrGetEnviron(eSoundEnviron);
	if (ptEnviron)
	{
		if (fNight)
		{
			dwSpot = ptEnviron->dwNightEvent;
			dwSound = ptEnviron->dwNightAmbience;
		}
		else
		{
			dwSpot = ptEnviron->dwDayEvent;
			dwSound = ptEnviron->dwDayAmbience;
		}
	}
	dwRainSound = SoundEnvIsRaining() ? 57 : 0;
	if (SoundEnvIsRaining() && EnvGetRainStrength() != 0.0f)
		nRain = (int)(__int64)(SoundEnvGetRainStrength() * 255.0f);

	if (dwSound != sgdwSoundEnv10145edc)
	{
		fCross = FALSE;
		if (dwSound == ptEnviron->dwDayAmbience && sgdwSoundEnv10145edc == ptEnviron->dwNightAmbience)
			fCross = TRUE;
		if (dwSound == ptEnviron->dwNightAmbience && sgdwSoundEnv10145edc == ptEnviron->dwDayAmbience)
			fCross = TRUE;
		if (fCross)
			SoundInstFadeToVolume(sgdwSoundEnv10145ed4, 0, 0, 250);
		else
		{
			SoundInstStopAmbienceExcept(dwSound, dwRainSound);
			SoundInstStopEventExcept(dwSpot, 0);
		}
		if (dwSound != sgdwSoundEnv10145edc)
		{
			if (dwSound)
			{
				sgdwSoundEnv10145ed4 = SoundInstCreateOrReuse(dwSound, NULL, 0, 0, 0);
				if (fCross)
				{
					SoundInstSetVolume(sgdwSoundEnv10145ed4, 0);
					SoundInstFadeToVolume(sgdwSoundEnv10145ed4, 255, 0, 250);
				}
				sgdwSoundEnv10145edc = dwSound;
			}
			else
			{
				sgdwSoundEnv10145ed4 = 0;
				sgdwSoundEnv10145edc = 0;
			}
		}
	}

	if (dwRainSound)
	{
		if (nRain && !sgdwSoundEnv10145ed8)
		{
			sgdwSoundEnv10145ed8 = SoundInstCreateOrReuse(sgdwSoundEnv10145ee0, NULL, 0, 0, 0);
			if (sgdwSoundEnv10145ed8)
				SoundInstSetVolume(sgdwSoundEnv10145ed8, nRain);
		}
		if (sgdwSoundEnv10145ed8)
		{
			nNow = SoundInstGetVolume(sgdwSoundEnv10145ed8);
			if (nRain > nNow)
				nStep = nRain >= nNow + 6 ? nNow + 6 : nRain;
			else
				nStep = nRain <= nNow - 6 ? nNow - 6 : nRain;
			if (nStep)
				SoundInstSetVolume(sgdwSoundEnv10145ed8, nStep);
			else
			{
				SoundInstStopByHandle(sgdwSoundEnv10145ed8);
				sgdwSoundEnv10145ed8 = 0;
			}
		}
		sgdwSoundEnv10145ee0 = dwRainSound;
	}
	else
	{
		SoundInstStopByHandle(sgdwSoundEnv10145ed8);
		sgdwSoundEnv10145ed8 = 0;
		sgdwSoundEnv10145ee0 = 0;
	}

	SoundChanSetEnviron(eSoundEnviron);

	if (dwSpot)
	{
		if (dwSpot != sgdwSoundEnv10145ee4)
		{
			sgdwSoundEnv10145ee8 = SoundSongRollSigned(ptEnviron->dwEventDelay / 3) + ptEnviron->dwEventDelay;
			nNow = (int)SoundSongRollBelow(sgdwSoundEnv10145ee8);
			sgdwSoundEnv10145ee4 = dwSpot;
			sgdwSoundEnv10145eec = dwTick - nNow;
		}
		if (dwTick - sgdwSoundEnv10145eec >= sgdwSoundEnv10145ee8)
		{
			dwInst = SoundInstCreateOrReuse(sgdwSoundEnv10145ee4, NULL, 0, 0, 0);
			if (dwInst)
			{

				nX = (SoundSongRollBelow(2) ? 1 : -1) * (int)SoundSongRollBetween(450, 750);
				nY = SoundSongRollSigned(100);
				SoundInstSetHandlePlace(dwInst, nX, nY, 0);
				sgdwSoundEnv10145eec = dwTick;
				sgdwSoundEnv10145ee8 = SoundSongRollSigned(ptEnviron->dwEventDelay / 3)
					+ ptEnviron->dwEventDelay;
			}
		}
	}
	if (dwLevel != sgdwSoundEnv10145ed0)
	{
		nGroup = ptEnviron->nMaterial1;
		nGroup2 = ptEnviron->nMaterial2;
		for (nSound = 2129; nSound < 2244; nSound += 4)
			SoundHdrClearRefCount(nSound);
		SoundEnvHoldMaterial(nGroup);
		SoundEnvHoldMaterial(nGroup2);
		sgdwSoundEnv10145ed0 = dwLevel;
	}
}
