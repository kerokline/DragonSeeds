/*
 * The decoder for the sound of the CD (xa.h).
 *
 * It was written from the public description of the hardware (psx-spx, "CDROM XA Audio ADPCM
 * Compression"), with no code of an emulator. The two discs have only sectors with 4 bits
 * for a sample at 37,800 samples a second, stereo or mono (measured, all sectors).
 *
 * The change to 44,100 samples a second uses the tables of that description. It says that
 * they are nearly correct, with small errors of rounding.
 */
#include <string.h>

#include "disc_image.h"
#include "platform.h"
#include "xa.h"

#define PARTS 18
#define PART_SIZE 128
#define UNITS 8
#define UNIT_SAMPLES 28

/* The bytes of the subheader, and the bits of the last one. */
#define RAW_FORMAT 19
#define FORMAT_STEREO 0x01
#define FORMAT_OTHER 0x7E /* not 0: another rate, 8 bits, or the emphasis */

/* The samples that wait. It is much more than the drive gives in one step. */
#define WAIT_SIZE 0x8000
/* The silence before a sound: the most samples in one vertical blank (sound.h). */
#define DELAY 738

#define TABLE_SIZE 29
#define RATE_IN 6 /* 6 samples at 37,800 are 7 samples at 44,100 */
#define RATE_OUT 7

static const short sTables[RATE_OUT][TABLE_SIZE] = {
    { 0, 0, 0, 0, 0, -0x2, 0xA, -0x22, 0x41, -0x54, 0x34, 0x9, -0x10A, 0x400, -0xA78, 0x234C,
      0x6794, -0x1780, 0xBCD, -0x623, 0x350, -0x16D, 0x6B, 0xA, -0x10, 0x11, -0x8, 0x3, -0x1 },
    { 0, 0, 0, -0x2, 0, 0x3, -0x13, 0x3C, -0x4B, 0xA2, -0xE3, 0x132, -0x43, -0x267, 0xC9D, 0x74BB,
      -0x11B4, 0x9B8, -0x5BF, 0x372, -0x1A8, 0xA6, -0x1B, 0x5, 0x6, -0x8, 0x3, -0x1, 0 },
    { 0, 0, -0x1, 0x3, -0x2, -0x5, 0x1F, -0x4A, 0xB3, -0x192, 0x2B1, -0x39E, 0x4F8, -0x5A6, 0x7939,
      -0x5A6, 0x4F8, -0x39E, 0x2B1, -0x192, 0xB3, -0x4A, 0x1F, -0x5, -0x2, 0x3, -0x1, 0, 0 },
    { 0, -0x1, 0x3, -0x8, 0x6, 0x5, -0x1B, 0xA6, -0x1A8, 0x372, -0x5BF, 0x9B8, -0x11B4, 0x74BB,
      0xC9D, -0x267, -0x43, 0x132, -0xE3, 0xA2, -0x4B, 0x3C, -0x13, 0x3, 0, -0x2, 0, 0, 0 },
    { -0x1, 0x3, -0x8, 0x11, -0x10, 0xA, 0x6B, -0x16D, 0x350, -0x623, 0xBCD, -0x1780, 0x6794,
      0x234C, -0xA78, 0x400, -0x10A, 0x9, 0x34, -0x54, 0x41, -0x22, 0xA, -0x1, 0, 0x1, 0, 0, 0 },
    { 0x2, -0x8, 0x10, -0x23, 0x2B, 0x1A, -0xEB, 0x27B, -0x548, 0xAFA, -0x16FA, 0x53E0, 0x3C07,
      -0x1249, 0x80E, -0x347, 0x15B, -0x44, -0x17, 0x46, -0x23, 0x11, -0x5, 0, 0, 0, 0, 0, 0 },
    { -0x5, 0x11, -0x23, 0x46, -0x17, -0x44, 0x15B, -0x347, 0x80E, -0x1249, 0x3C07, 0x53E0, -0x16FA,
      0xAFA, -0x548, 0x27B, -0xEB, 0x1A, 0x2B, -0x23, 0x10, -0x8, 0x2, 0, 0, 0, 0, 0, 0 },
};

static short sWait[WAIT_SIZE][2];
static unsigned int sFirst, sCount;
static int sHistory[2][2];
static short sLast[2][32]; /* the samples before the change of the rate */
static unsigned int sLastAt;
static int sStep;
static unsigned char sVolume[4] = { 0x80, 0, 0x80, 0 };

static short Limit(int value)
{
    return (short)(value < -0x8000 ? -0x8000 : value > 0x7FFF ? 0x7FFF : value);
}

void Xa_DecodeUnit(const unsigned char *part, int unit, short *out, int *history)
{
    static const int filters[4][2] = { { 0, 0 }, { 60, 0 }, { 115, -52 }, { 98, -55 } };
    int range = part[4 + unit] & 0xF;
    const int *filter = filters[part[4 + unit] >> 4 & 3];
    int i;

    if (range > 12) {
        range = 9;
    }
    for (i = 0; i < UNIT_SAMPLES; i++) {
        int bits = part[16 + i * 4 + unit / 2] >> (unit & 1) * 4 & 0xF;
        int sample = (bits >= 8 ? bits - 16 : bits) * (1 << (12 - range));

        out[i] = Limit(sample + ((history[0] * filter[0] + history[1] * filter[1] + 32) >> 6));
        history[1] = history[0];
        history[0] = out[i];
    }
}

static void Put(int left, int right)
{
    short *place = sWait[(sFirst + sCount) % WAIT_SIZE];

    if (sCount == WAIT_SIZE) {
        Platform_Stop("The CD gives more sound than the program plays.");
    }
    place[0] = (short)left;
    place[1] = (short)right;
    sCount++;
}

static int Interpolate(const short *last, const short *table)
{
    int sum = 0;
    unsigned int i;

    for (i = 0; i < TABLE_SIZE; i++) {
        sum += last[(sLastAt - 1 - i) & 31] * table[i] / 0x8000;
    }
    return Limit(sum);
}

/* One sample at 37,800 a second. */
static void AddSample(int left, int right)
{
    int i;

    sLast[0][sLastAt & 31] = (short)left;
    sLast[1][sLastAt & 31] = (short)right;
    sLastAt++;
    if (++sStep < RATE_IN) {
        return;
    }
    sStep = 0;
    for (i = 0; i < RATE_OUT; i++) {
        Put(Interpolate(sLast[0], sTables[i]), Interpolate(sLast[1], sTables[i]));
    }
}

void Xa_PlaySector(const unsigned char *raw)
{
    short samples[UNITS][UNIT_SAMPLES];
    int isStereo = raw[RAW_FORMAT] & FORMAT_STEREO;
    int part, unit, i;

    if (raw[RAW_FORMAT] & FORMAT_OTHER) {
        Platform_Stop("A sector of the CD has sound in the form 0x%02X. This is not ready.", raw[RAW_FORMAT]);
    }
    if (sCount == 0) {
        for (i = 0; i < DELAY; i++) {
            Put(0, 0);
        }
    }
    for (part = 0; part < PARTS; part++) {
        for (unit = 0; unit < UNITS; unit++) {
            Xa_DecodeUnit(raw + DISC_RAW_DATA + part * PART_SIZE, unit, samples[unit], sHistory[isStereo ? unit & 1 : 0]);
        }
        for (unit = 0; unit < UNITS; unit += isStereo ? 2 : 1) {
            for (i = 0; i < UNIT_SAMPLES; i++) {
                AddSample(samples[unit][i], samples[isStereo ? unit + 1 : unit][i]);
            }
        }
    }
}

/* The samples that wait stay. They are the end of the sound before this one. */
void Xa_Start(void)
{
    memset(sHistory, 0, sizeof(sHistory));
}

void Xa_SetVolume(const unsigned char *volume)
{
    memcpy(sVolume, volume, sizeof(sVolume));
}

int Xa_Read(short *out, int frames)
{
    int i;

    if (sCount == 0) {
        return 0;
    }
    for (i = 0; i < frames; i++) {
        int left = 0, right = 0;

        if (sCount > 0) {
            left = sWait[sFirst][0];
            right = sWait[sFirst][1];
            sFirst = (sFirst + 1) % WAIT_SIZE;
            sCount--;
        }
        out[i * 2] = Limit((left * sVolume[0] + right * sVolume[3]) >> 7);
        out[i * 2 + 1] = Limit((right * sVolume[2] + left * sVolume[1]) >> 7);
    }
    return 1;
}
