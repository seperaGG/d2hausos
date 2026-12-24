#ifndef D2SOUND_IMPORTS_H
#define D2SOUND_IMPORTS_H

/* The functions D2sound.dll exports, in the order of its ordinals; the types are the exporter's (D2sound/), the names mostly ours */
#include <windows.h>

struct IDirectSound;
struct tWAVEFORMATEX;
struct D2SAMPLE;
struct D2SOUNDENVIRONMENT;
struct D2SOUNDLISTNODE;

void __fastcall D2SoundInit(BOOL fExpansion);
void __fastcall D2SoundShutdown(void);
IDirectSound *__fastcall D2SoundGetDirectSound(void);
BOOL __fastcall D2SoundIs3D(void);
BOOL __fastcall D2SoundIsEaxWanted(void);
BOOL __fastcall D2SoundReturnFalse(void);
void __fastcall D2SoundSetEnvironment(D2SOUNDENVIRONMENT *ptEnvironment);
D2SAMPLE *__fastcall D2SoundSmpCreate(DWORD dwFlags);
void __fastcall D2SoundSmpFree(D2SAMPLE *ptSample);
void __fastcall D2SoundSmpReset(D2SAMPLE *ptSample);
BOOL __fastcall D2SoundSmpSetWave(D2SAMPLE *ptSample, void *pbWaveData, DWORD dwWaveSize);
BOOL __fastcall D2SoundSmpPlay(D2SAMPLE *ptSample);
void __fastcall D2SoundSmpStop(D2SAMPLE *ptSample);
BOOL __fastcall D2SoundSmpIsPlaying(D2SAMPLE *ptSample);
HRESULT __fastcall D2SoundSmpSetVolume(D2SAMPLE *ptSample, int nVolume);
int __fastcall D2SoundSmpGetVolume(D2SAMPLE *ptSample);
HRESULT __fastcall D2SoundSmpSetPan(D2SAMPLE *ptSample, int nPan);
void __fastcall D2SoundSmpSetPosition(D2SAMPLE *ptSample, float fX, float fY, float fZ);
DWORD __fastcall D2SoundSmpGetStreamPosition(D2SAMPLE *ptSample);
void __fastcall D2SoundSmpSetLoop(D2SAMPLE *ptSample, BOOL fLoop);
void __fastcall D2SoundSmpSetLoopBlockStart(D2SAMPLE *ptSample, DWORD dwLoopBlockStart);
void __fastcall D2SoundSmpSetReverbMix(D2SAMPLE *ptSample, float fReverbMix);
void __fastcall D2SoundSmpSetReverbLevel(D2SAMPLE *ptSample, float fLevel);
BOOL __fastcall D2SoundSmpIsStream(D2SAMPLE *ptSample);
void __fastcall D2SoundSmpFade(D2SAMPLE *ptSample, int nVolume, int nDuration);
BOOL __fastcall D2SoundSmpPlayStream(D2SAMPLE *ptSample, const char *pszFile, DWORD dwPosition, BOOL fFlag40000);
void __fastcall D2SoundSmpStopStream(D2SAMPLE *ptSample);
void __fastcall D2SoundSmpSetMasterVolume(int nVolume);
int __fastcall D2SoundSmpGetMasterVolume(void);
void __fastcall D2SoundSmpFadeOutMaster(int nDuration);
BOOL __fastcall D2SoundSmpMusicPlay(const char *pszFile, BOOL fFlag40000);
void __fastcall D2SoundSmpMusicStop(void);
BOOL __fastcall D2SoundSmpMusicIsPlaying(void);
BOOL __fastcall D2SoundSmpMusicNext(void);
void __fastcall D2SoundSmpMusicSetState(DWORD dwState);
DWORD __fastcall D2SoundSmpGetState(void);
void __fastcall D2SoundFastInit(void);
void __fastcall D2SoundFastShutdown(void);
void __fastcall D2SoundFastLoad(const char *pszFile);
void __fastcall D2SoundFastPlay(const char *pszFile);
BOOL __fastcall D2SoundFastIsPlaying(void);
void __fastcall D2SoundFastStopAll(void);
void __fastcall D2SoundFastFadeAll(void);
void __fastcall D2SoundLoadConfig(void);
DWORD __fastcall D2SoundGetSoundMixer(void);
DWORD __fastcall D2SoundSetSoundMixer(DWORD dwValue);
DWORD __fastcall D2SoundGetMasterVolume(void);
DWORD __fastcall D2SoundSetMasterVolume(DWORD dwValue);
DWORD __fastcall D2SoundGetMusicVolume(void);
DWORD __fastcall D2SoundSetMusicVolume(DWORD dwValue);
DWORD __fastcall D2SoundGetPositionalBias(void);
DWORD __fastcall D2SoundSetPositionalBias(DWORD dwValue);
DWORD __fastcall D2SoundGetNpcSpeech(void);
DWORD __fastcall D2SoundSetNpcSpeech(DWORD dwValue);
float __stdcall D2SoundUtilRatioToDecibels(float fMin, float fMax, float fValue);
float __stdcall D2SoundUtilMillibelsToGain(float fMillibels);
void *__fastcall D2SoundUtilParseWave(void *pbWaveData, DWORD *pdwWaveSize, struct tWAVEFORMATEX *ptFormat);
void __fastcall D2SoundUtilCalcVolumePan(int *pnVolume, int *pnPan, float fX, float fY, float fZ);
D2SOUNDLISTNODE *__fastcall D2SoundUtilListPush(D2SOUNDLISTNODE **pptHead, void *pItem);
void __fastcall D2SoundUtilListRemove(D2SOUNDLISTNODE **pptHead, void *pItem);
BOOL __fastcall D2SoundUtilListContains(D2SOUNDLISTNODE *ptHead, void *pItem);
int __fastcall D2SoundUtilListCount(D2SOUNDLISTNODE *ptHead);
void __fastcall D2SoundUtilListFree(D2SOUNDLISTNODE **pptHead);
D2SOUNDLISTNODE *__fastcall D2SoundUtilListAppend(D2SOUNDLISTNODE **pptHead, void *pItem);
BOOL __fastcall D2SoundSmpIsBufferPlaying(D2SAMPLE *ptSample);
void __fastcall D2SoundSmpMusicFade(void);
BOOL __fastcall D2SoundFastIsActive(void);
void __fastcall D2SoundSmpNothingFirst(void);
void __fastcall D2SoundSmpNothingSecond(void);
DWORD __fastcall D2SoundGetOptionsMusic(void);
DWORD __fastcall D2SoundSetOptionsMusic(DWORD dwValue);

#endif
