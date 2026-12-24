#define D2_THIS_FILE "C:\\Projects\\Diablo2\\Source\\D2Client\\Sound\\SoundSong.cpp"
#define D2CRT_INLINE_SQRT
#include "D2Client.h"
#include "D2Macros.h"
DWORD sgadwSoundSongPlace[28] = {0};
DWORD sgdwSoundSongLevelTick = 0;
DWORD sgdwSoundSongStartTick = 0;
int sgeSoundSong = 0;
DWORD sgdwSoundSongLevel = 0;
DWORD sgdwSoundSongPlaceTick = 0;
BOOL sgfSoundSongQuest = 0;
int sgeSoundSongQuest = 0;
DWORD sgdwSoundSongQuestStart = 0;
BOOL sgfSoundSongQuestWait = 0;
int sgeSoundSongVoice = 0;
DWORD sgdwSoundSongVoiceStart = 0;
BOOL sgfSoundSongVoiceWait = 0;
DWORD sgdwSoundSongQuestEnd = 0;
DWORD sgdwSoundSongLevelSounds = 0;
static DWORD sgdwSoundSongUnused6fc040d4 = 0;
#define SOUNDSONG_LEVELTICKS	75
#define SOUNDSONG_LEVELSOUNDS	62
#define SOUNDSONG_PLACETICKS	125
#define SOUNDSONG_PAUSE			50

void __fastcall SoundSongInit(void)
{
	int i;

	sgdwSoundSongLevelTick = 0;
	sgdwSoundSongStartTick = 0;
	sgeSoundSong = 0;
	sgdwSoundSongLevel = 0;
	sgdwSoundSongPlaceTick = 0;
	sgfSoundSongQuest = FALSE;
	sgdwSoundSongLevelSounds = 0;
	for (i = 0; i < ESOUND_LAST_SONG_SOUND - ESOUND_FIRST_SONG_SOUND + 1; i++)
		sgadwSoundSongPlace[i] = 0;
}

void __fastcall SoundSongUpdate(DWORD dwTick)
{
	DWORD dwLevel;
	int eSongSound;
	SOUNDENVIRON *ptEnviron;
	BOOL fMusic;
	BOOL fChange;
	UNIT *ptPlayer;
	SOUNDHEADER *ptHeader;
	DWORD dwPlace;
	DWORD dwFlags;
	DWORD hInst;
	int nAt;

	dwLevel = SoundHdrGetPlayerLevelId();
	if (!dwLevel)
		return;
	if (dwLevel != sgdwSoundSongLevel)
	{
		sgdwSoundSongLevel = dwLevel;
		sgdwSoundSongLevelTick = dwTick;
	}
	eSongSound = 0;
	ptEnviron = SoundHdrGetEnviron((int)SoundHdrGetPlayerSoundEnv());
	if (ptEnviron)
	{
		eSongSound = ptEnviron->nSong;
		if (eSongSound && (eSongSound < ESOUND_FIRST_SONG_SOUND || eSongSound > ESOUND_LAST_SONG_SOUND))
			eSongSound = 0;
	}
	if ((int)D2SoundGetMasterVolume() && (int)D2SoundGetMusicVolume())
		fMusic = TRUE;
	else
		fMusic = FALSE;
	fChange = FALSE;
	if (!sgeSoundSong)
		fChange = TRUE;
	if (!fMusic)
		fChange = TRUE;
	if (dwTick - sgdwSoundSongLevelTick >= SOUNDSONG_LEVELTICKS)
		fChange = TRUE;
	if (sgeSoundSong != eSongSound && fChange)
	{
		sgeSoundSong = eSongSound;
		sgdwSoundSongPlaceTick = dwTick;
	}
	if (!fMusic)
		SoundInstStopSongs();
	if (!sgeSoundSong)
		SoundInstStopSongs();
	if (sgfSoundSongQuest)
	{
		if (sgfSoundSongQuestWait && GameGetFrameNumber() >= sgdwSoundSongQuestStart)
		{
			SoundInstCreateOrReuse(sgeSoundSongQuest, NULL, 0, 0, 0);
			sgfSoundSongQuestWait = FALSE;
		}
		if (sgfSoundSongVoiceWait && GameGetFrameNumber() >= sgdwSoundSongVoiceStart)
		{
			ptPlayer = UnitGetPlayer();
			if (!UnitIsDead(ptPlayer))
				SoundInstCreateOrReuse(sgeSoundSongVoice, ptPlayer, 0, 0, 0);
			sgfSoundSongVoiceWait = FALSE;
		}
		if (GameGetFrameNumber() < sgdwSoundSongQuestEnd)
			return;
		sgfSoundSongQuest = FALSE;
		if (fMusic)
			SoundInstStopSound(sgeSoundSongQuest);
	}
	if (sgeSoundSong && fMusic && !SoundInstFindHandleBySound(sgeSoundSong))
	{
		dwPlace = sgadwSoundSongPlace[sgeSoundSong - ESOUND_FIRST_SONG_SOUND];
		if (!SoundInstTestMusicNotReleased() && !dwPlace)
			dwFlags = 2;
		else
			dwFlags = 0;
		SoundInstStopSongs();
		SoundInstCreateOrReuse(sgeSoundSong, NULL, 0, dwFlags, dwPlace);
		sgdwSoundSongStartTick = dwTick;
	}
	if (sgdwSoundSongLevel != sgdwSoundSongLevelSounds && dwTick - sgdwSoundSongLevelTick >= SOUNDSONG_LEVELSOUNDS)
	{
		UnitSndPlayLevelSong();
		sgdwSoundSongLevelSounds = sgdwSoundSongLevel;
	}
	if (sgeSoundSong && dwTick > sgdwSoundSongPlaceTick + SOUNDSONG_PLACETICKS)
	{
		ptHeader = SoundHdrGet(sgeSoundSong);
		hInst = SoundInstFindHandleBySound(sgeSoundSong);
		if (hInst && SoundInstTestOnChannel(hInst))
		{
			nAt = (int)SoundInstGetStreamPosition(hInst);
			dwPlace = 0;
			if (nAt >= 0 && nAt < (int)ptHeader->adwBlocks[0])
				dwPlace = ptHeader->adwBlocks[0];
			if (nAt >= (int)ptHeader->adwBlocks[0] && nAt < (int)ptHeader->adwBlocks[1])
				dwPlace = ptHeader->adwBlocks[1];
			if (nAt >= (int)ptHeader->adwBlocks[1] && nAt < (int)ptHeader->adwBlocks[2])
				dwPlace = ptHeader->adwBlocks[2];
			sgdwSoundSongPlaceTick = dwTick;
			sgadwSoundSongPlace[sgeSoundSong - ESOUND_FIRST_SONG_SOUND] = dwPlace;
		}
	}
}

DWORD __fastcall SoundSongScheduleQuest(int eSound, DWORD dwDelay, DWORD dwLength, DWORD nBlock, int eVoice, DWORD dwVoiceDelay, BOOL fVoice)
{
	SOUNDHEADER *ptHeader;
	DWORD hInst;

	if (sgeSoundSong)
	{
		ptHeader = SoundHdrGet(sgeSoundSong);
		hInst = SoundInstFindHandleBySound(sgeSoundSong);
		if (hInst && SoundInstTestOnChannel(hInst))
		{
			sgadwSoundSongPlace[sgeSoundSong - ESOUND_FIRST_SONG_SOUND] =
				nBlock > 0 ? ptHeader->adwBlocks[nBlock - 1] : 0;
			sgdwSoundSongPlaceTick = SoundHdrGetTick();
		}
	}
	SoundInstStopSongs();
	sgeSoundSongQuest = eSound;
	sgfSoundSongQuest = TRUE;
	sgdwSoundSongQuestStart = GameGetFrameNumber() + dwDelay;
	sgfSoundSongQuestWait = TRUE;
	sgeSoundSongVoice = eVoice;
	sgdwSoundSongVoiceStart = GameGetFrameNumber() + dwVoiceDelay;
	sgfSoundSongVoiceWait = fVoice;
	sgdwSoundSongQuestEnd = GameGetFrameNumber() + dwLength;
	return sgdwSoundSongQuestEnd;
}

void __fastcall SoundSongDelayQuestUnitSound(DWORD dwDelay, BOOL fVoice)
{
	if (sgfSoundSongQuest)
	{
		if (fVoice)
			sgdwSoundSongVoiceStart = GameGetFrameNumber() + dwDelay;
		sgfSoundSongVoiceWait = fVoice;
		sgdwSoundSongQuestEnd = sgdwSoundSongVoiceStart + SOUNDSONG_PAUSE;
	}
}

DWORD __fastcall SoundSongRollBelow(DWORD nRange)
{
	DWORD *ptSeed;

	ptSeed = &UnitGetPlayer()->tSeed;
	if (nRange) {
		return SeedRand(ptSeed, nRange); }
	return 0;
}

DWORD __fastcall SoundSongRollBetween(DWORD dwFrom, DWORD dwTo)
{
	return SoundSongRollBelow(dwTo - dwFrom + 1) + dwFrom;
}

int __fastcall SoundSongRollSigned(int nRange)
{
	return (int)SoundSongRollBelow((DWORD)(2 * nRange + 1)) - nRange;
}

long double __stdcall SoundSongCalcDistance(float flX, float flY)
{
	return sqrt(flX * flX + flY * flY);
}
