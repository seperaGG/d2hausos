#define D2_THIS_FILE "C:\\D2\\Source\\D2Client\\ENGINE\\CapAVI.cpp"
#include "D2Client.h"
#include "D2Macros.h"
#include <vfw.h>

#define CAP_WIDTH 640
#define CAP_HEIGHT 480
#define CAP_FRAMESIZE (CAP_WIDTH * CAP_HEIGHT)
#define CAP_NUMBUFFERS 3
#define CAP_BUFFERSIZE 32768
#define CAP_MSG_WAVEDATA 960

static const char *const sgpszCapVideoFile = "CAP%4.4x.AVI";
static const char *const sgpszCapAudioFile = "AUD%4.4x.WAV";

#define sgtCapRiffChunk sgtCapRiffChunk_c4fw
#define sgabCapWaveBuffers sgabCapWaveBuffers_vijz
#define sgtCapMmioInfo sgtCapMmioInfo_o760
#define sgatCapWaveHdr sgatCapWaveHdr_qngw
#define sgtCapChunk sgtCapChunk_j91j
MMCKINFO sgtCapRiffChunk;
BYTE sgabCapWaveBuffers[3][32768];
MMIOINFO sgtCapMmioInfo;
WAVEHDR sgatCapWaveHdr[3];
MMCKINFO sgtCapChunk;
BOOL sgfCapturing = 0;
DWORD sgnCapFile = 0;
DWORD sgdwCap10163448 = 0;
DWORD sgdwCapStartTick = 0;
PAVIFILE sgpCapAviFile = {0};
PAVISTREAM sgpCapAviStream = {0};
PAVISTREAM sgpCapAviCompressed = {0};
BYTE *sgpbCapFrame = 0;
HWAVEIN sghCapWaveIn = {0};
HMMIO sghCapMmio = {0};
DWORD sgdwCapUnused10163468 = 0;
BYTE sgbCapUnused1016346c = 0;

static void __stdcall CapAviWaveData(_PARAMS *ptMsg);
static BOOL __fastcall CapAviStart(void);

static void __fastcall CapAviStop(void)
{
	WndProcUnregisterOne(D2GfxWindowGetHandle(), 0, CAP_MSG_WAVEDATA, CapAviWaveData);
	if (sghCapWaveIn)
	{
		waveInClose(sghCapWaveIn);
		sghCapWaveIn = NULL;
	}
	if (sghCapMmio)
	{
		sgtCapMmioInfo.dwFlags |= MMIO_DIRTY;
		mmioSetInfo(sghCapMmio, &sgtCapMmioInfo, 0);
		mmioAscend(sghCapMmio, &sgtCapChunk, 0);
		mmioAscend(sghCapMmio, &sgtCapRiffChunk, 0);
		mmioClose(sghCapMmio, 0);
		sghCapMmio = NULL;
	}
	if (sgpCapAviCompressed)
	{
		AVIStreamRelease(sgpCapAviCompressed);
		sgpCapAviCompressed = NULL;
	}
	if (sgpCapAviStream)
	{
		AVIStreamRelease(sgpCapAviStream);
		sgpCapAviStream = NULL;
	}
	if (sgpCapAviFile)
	{
		AVIFileRelease(sgpCapAviFile);
		sgpCapAviFile = NULL;
	}
	AVIFileExit();
#line 334
	D2FREE2(sgpbCapFrame);
}

void __fastcall CapAviToggle(void)
{
	if (sgfCapturing)
	{
		CapAviStop();
		sgfCapturing = FALSE;
		return;
	}
	sgfCapturing = CapAviStart();
}

static void __stdcall CapAviWaveData(_PARAMS *ptMsg)
{
	WAVEHDR *ptHdr = (WAVEHDR *)ptMsg->dwLParam;
	DWORD i;

	for (i = 0; i < ptHdr->dwBytesRecorded; i++)
	{
		if (sgtCapMmioInfo.pchNext == sgtCapMmioInfo.pchEndWrite)
		{
			sgtCapMmioInfo.dwFlags |= MMIO_DIRTY;
			mmioAdvance(sghCapMmio, &sgtCapMmioInfo, MMIO_WRITE);
		}
		*sgtCapMmioInfo.pchNext = ptHdr->lpData[i];
		sgtCapMmioInfo.pchNext++;
	}
	waveInAddBuffer(sghCapWaveIn, ptHdr, sizeof(WAVEHDR));
	ptMsg->dwResult = 0;
	ptMsg->dwHandled = 1;
}

static BOOL __fastcall CapAviStart(void)
{
	char szAudioFile[MAX_PATH];
	char szVideoFile[MAX_PATH];
	AVISTREAMINFOA tStreamInfo;
	AVICOMPRESSOPTIONS tOptions;
	struct
	{
		BITMAPINFOHEADER tHeader;
		RGBQUAD atColors[256];
	} tFormat;
	WAVEFORMATEX tWave;
	DWORD *pdw;
	int i, k;

	wsprintfA(szAudioFile, sgpszCapAudioFile, sgnCapFile);
	wsprintfA(szVideoFile, sgpszCapVideoFile, sgnCapFile++);
	AVIFileInit();
	for (;;)
	{
		if (AVIFileOpenA(&sgpCapAviFile, szVideoFile, OF_WRITE | OF_CREATE, NULL))
			break;
		pdw = (DWORD *)&tStreamInfo;
		for (k = 0; k < (int)(sizeof tStreamInfo / 4); k++)
			pdw[k] = 0;
		tStreamInfo.fccType = streamtypeVIDEO;
		tStreamInfo.fccHandler = 0;
		tStreamInfo.dwScale = 1;
		tStreamInfo.dwRate = 1000;
		tStreamInfo.dwSuggestedBufferSize = CAP_FRAMESIZE;
		SetRect(&tStreamInfo.rcFrame, 0, 0, CAP_WIDTH, CAP_HEIGHT);
		if (AVIFileCreateStreamA(sgpCapAviFile, &sgpCapAviStream, &tStreamInfo))
			break;
		pdw = (DWORD *)&tOptions;
		for (k = 0; k < (int)(sizeof tOptions / 4); k++)
			pdw[k] = 0;
		tOptions.fccType = streamtypeVIDEO;
		tOptions.fccHandler = mmioFOURCC('D', 'I', 'B', ' ');
		tOptions.dwFlags = AVICOMPRESSF_VALID;
		if (AVIMakeCompressedStream(&sgpCapAviCompressed, sgpCapAviStream, &tOptions, NULL))
			break;
		tFormat.tHeader.biSize = sizeof(BITMAPINFOHEADER);
		tFormat.tHeader.biWidth = CAP_WIDTH;
		tFormat.tHeader.biHeight = -CAP_HEIGHT;
		tFormat.tHeader.biPlanes = 1;
		tFormat.tHeader.biBitCount = 8;
		tFormat.tHeader.biCompression = BI_RGB;
		tFormat.tHeader.biSizeImage = CAP_FRAMESIZE;
		tFormat.tHeader.biXPelsPerMeter = 0;
		tFormat.tHeader.biYPelsPerMeter = 0;
		tFormat.tHeader.biClrUsed = 256;
		tFormat.tHeader.biClrImportant = 0;
		if (AVIStreamSetFormat(sgpCapAviCompressed, 0, &tFormat, sizeof tFormat))
			break;
		pdw = (DWORD *)&sgtCapMmioInfo;
		for (k = 0; k < (int)(sizeof sgtCapMmioInfo / 4); k++)
			pdw[k] = 0;
		tWave.wFormatTag = WAVE_FORMAT_PCM;
		tWave.nChannels = 2;
		tWave.nSamplesPerSec = 22050;
		tWave.nAvgBytesPerSec = 88200;
		tWave.nBlockAlign = 4;
		tWave.wBitsPerSample = 16;
		tWave.cbSize = 0;
		sgtCapMmioInfo.cchBuffer = CAP_BUFFERSIZE;
		sghCapMmio = mmioOpenA(szAudioFile, &sgtCapMmioInfo, MMIO_ALLOCBUF | MMIO_CREATE | MMIO_READWRITE);
		if (!sghCapMmio)
			break;
		memset(&sgtCapRiffChunk, 0, sizeof(sgtCapRiffChunk));
		sgtCapRiffChunk.fccType = mmioFOURCC('W', 'A', 'V', 'E');
		sgtCapRiffChunk.cksize = 0;
		if (mmioCreateChunk(sghCapMmio, &sgtCapRiffChunk, MMIO_CREATERIFF))
			break;
		memset(&sgtCapChunk, 0, sizeof(sgtCapChunk));
		sgtCapChunk.ckid = mmioFOURCC('f', 'm', 't', ' ');
		sgtCapChunk.cksize = sizeof(PCMWAVEFORMAT);
		if (mmioCreateChunk(sghCapMmio, &sgtCapChunk, 0))
			break;
		if (mmioWrite(sghCapMmio, (char *)&tWave, sizeof(PCMWAVEFORMAT)) != sizeof(PCMWAVEFORMAT))
			break;
		if (mmioAscend(sghCapMmio, &sgtCapChunk, 0))
			break;
		sgtCapChunk.ckid = mmioFOURCC('d', 'a', 't', 'a');
		sgtCapChunk.cksize = 0;
		if (mmioCreateChunk(sghCapMmio, &sgtCapChunk, 0))
			break;
		if (mmioGetInfo(sghCapMmio, &sgtCapMmioInfo, 0))
			break;
		WndProcRegisterOne(D2GfxWindowGetHandle(), 0, CAP_MSG_WAVEDATA, CapAviWaveData);
		if (waveInOpen(&sghCapWaveIn, WAVE_MAPPER, &tWave, (DWORD)D2GfxWindowGetHandle(), 0, CALLBACK_WINDOW))
			break;
		for (i = 0; i < CAP_NUMBUFFERS; i++)
		{
			pdw = (DWORD *)&sgatCapWaveHdr[i];
			for (k = 0; k < (int)(sizeof(WAVEHDR) / 4); k++)
				pdw[k] = 0;
			sgatCapWaveHdr[i].lpData = (LPSTR)sgabCapWaveBuffers[i];
			sgatCapWaveHdr[i].dwBufferLength = CAP_BUFFERSIZE;
			waveInPrepareHeader(sghCapWaveIn, &sgatCapWaveHdr[i], sizeof(WAVEHDR));
			waveInAddBuffer(sghCapWaveIn, &sgatCapWaveHdr[i], sizeof(WAVEHDR));
		}
		waveInStart(sghCapWaveIn);
		sgdwCap10163448 = 0;
#line 261
		sgpbCapFrame = (BYTE *)D2ALLOC2(CAP_FRAMESIZE);
		sgdwCapStartTick = GetTickCount();
		return TRUE;
	}
	if (sghCapWaveIn)
	{
		waveInClose(sghCapWaveIn);
		WndProcUnregisterOne(D2GfxWindowGetHandle(), 0, CAP_MSG_WAVEDATA, CapAviWaveData);
		sghCapWaveIn = NULL;
	}
	if (sghCapMmio)
	{
		mmioClose(sghCapMmio, 0);
		sghCapMmio = NULL;
	}
	if (sgpCapAviCompressed)
	{
		AVIStreamRelease(sgpCapAviCompressed);
		sgpCapAviCompressed = NULL;
	}
	if (sgpCapAviStream)
	{
		AVIStreamRelease(sgpCapAviStream);
		sgpCapAviStream = NULL;
	}
	if (sgpCapAviFile)
	{
		AVIFileRelease(sgpCapAviFile);
		sgpCapAviFile = NULL;
	}
	AVIFileExit();
	return FALSE;
}
