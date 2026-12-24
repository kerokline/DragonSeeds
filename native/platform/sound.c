/*
 * The sound chip in the program, and the WAV file (sound.h).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "frame_clock.h"
#include "platform.h"
#include "sound.h"
#include "spu.h"
#include "xa.h"

static Spu sSpu;
static int sPart; /* the part of a sample that is left, in 1/59826 */
static SoundOutput sOutput;
static FILE *sWave;
static unsigned long long sWaveSize;

void Sound_Write(unsigned int offset, unsigned int value)
{
    Spu_WriteRegister(&sSpu, offset, value);
}

unsigned int Sound_Read(unsigned int offset)
{
    return Spu_ReadRegister(&sSpu, offset);
}

void Sound_WriteRam(unsigned int address, const void *data, unsigned int size)
{
    Spu_WriteRam(&sSpu, address, data, size);
}

static void Put32(unsigned char *place, unsigned int value)
{
    int i;

    for (i = 0; i < 4; i++) {
        place[i] = (unsigned char)(value >> i * 8);
    }
}

/* The header of the file, for the samples until now. Its sizes have 32 bits, which is enough for
   6.7 hours. In a longer file the two are 0xFFFFFFFF: the sound goes to the end of the file. */
static void WriteWaveHeader(void)
{
    unsigned char header[44] = "RIFF....WAVEfmt ";
    unsigned long long rest = sizeof(header) - 8;
    int isLong = sWaveSize + rest > 0xFFFFFFFF;

    Put32(&header[4], isLong ? 0xFFFFFFFF : (unsigned int)(sWaveSize + rest));
    Put32(&header[16], 16);
    Put32(&header[20], 2u << 16 | 1); /* two channels, and samples with no compression */
    Put32(&header[24], SPU_RATE);
    Put32(&header[28], SPU_RATE * 4);
    Put32(&header[32], 16u << 16 | 4);
    memcpy(&header[36], "data", 4);
    Put32(&header[40], isLong ? 0xFFFFFFFF : (unsigned int)sWaveSize);
    if (fwrite(header, sizeof(header), 1, sWave) != 1) {
        Platform_Stop("The program cannot write the sound file.");
    }
}

static void CloseWave(void)
{
    if (fseek(sWave, 0, SEEK_SET) != 0) {
        fputs("The program cannot write the size in the sound file.\n", stderr);
        return;
    }
    WriteWaveHeader();
    fclose(sWave);
}

void Sound_OpenWave(const char *path)
{
    sWave = fopen(path, "wb");
    if (sWave == NULL) {
        Platform_Stop("The program cannot write the file %s.", path);
    }
    WriteWaveHeader();
    atexit(CloseWave);
}

static void WriteWave(const short *samples, int frames)
{
    unsigned char bytes[SOUND_FRAME_MAX * 4];
    size_t size = (size_t)frames * 4;
    int i;

    for (i = 0; i < frames * 2; i++) {
        bytes[i * 2] = (unsigned char)samples[i];
        bytes[i * 2 + 1] = (unsigned char)((unsigned short)samples[i] >> 8);
    }
    if (fwrite(bytes, 1, size, sWave) != size) {
        Platform_Stop("The program cannot write the sound file.");
    }
    sWaveSize += size;
}

/* The chip runs also when no part of the program gets its samples: the library reads the
   envelopes, so they must be the same in each run. */
static void RunChip(void)
{
    short samples[SOUND_FRAME_MAX * 2], cd[SOUND_FRAME_MAX * 2];
    int frames;

    /* 737.1 samples */
    sPart += SPU_RATE * 1000;
    frames = sPart / CLOCK_FRAMES_IN_1000_SECONDS;
    sPart %= CLOCK_FRAMES_IN_1000_SECONDS;
    Spu_Render(&sSpu, samples, Xa_Read(cd, frames) ? cd : NULL, frames);
    if (sWave != NULL) {
        WriteWave(samples, frames);
    }
    if (sOutput != NULL) {
        sOutput(samples, frames);
    }
}

void Sound_Start(void)
{
    Spu_Reset(&sSpu);
    Clock_SetSoundFrame(RunChip);
}

void Sound_SetOutput(SoundOutput output)
{
    sOutput = output;
}
