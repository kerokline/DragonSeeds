/*
 * The test of the model of the sound chip (spu.c). It uses no game data.
 *
 *   spu-test state      Check the parts of the chip. The expected values are worked out
 *                       from psx-spx, by hand or by a second routine in this file.
 *   spu-test stop CASE  Do something that must stop the program.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "platform.h"
#include "spu.h"

static int sErrors, sChecks;
static Spu sSpu;
static short sOut[2 * 44100 * 3];

static void Expect(const char *name, int is, int expected)
{
    sChecks++;
    if (is != expected) {
        printf("ERROR: %s is %d. It must be %d.\n", name, is, expected);
        sErrors++;
    }
}

static void Write(unsigned int offset, unsigned int value) { Spu_WriteRegister(&sSpu, offset, value); }
static void Render(int frames) { Spu_Render(&sSpu, sOut, NULL, frames); }
static int Level(int voice) { return (int)Spu_ReadRegister(&sSpu, voice * 0x10 + SPU_VOICE_ENVELOPE); }

/* A block in which each nibble has one value. */
static void PutBlock(unsigned int address, int header, int flags, int nibble)
{
    unsigned char block[16];

    memset(block, nibble << 4 | nibble, sizeof(block));
    block[0] = (unsigned char)header;
    block[1] = (unsigned char)flags;
    Spu_WriteRam(&sSpu, address, block, sizeof(block));
}

/* The chip on, both main volumes at the maximum, and a block at 0x1000 that repeats. */
static void Start(int nibble)
{
    Spu_Reset(&sSpu);
    Write(SPU_CONTROL, 0xC000);
    Write(SPU_MAIN_LEFT, 0x3FFF);
    Write(SPU_MAIN_RIGHT, 0x3FFF);
    PutBlock(0x1000, 0, 7, nibble);
    Write(SPU_VOICE_START, 0x1000 / 8);
    Write(SPU_VOICE_ADSR1, 0x00FF);
}

static void KeyOnAndWait(unsigned int mask)
{
    Write(SPU_KEY_ON, mask);
    Render(SPU_KEY_ON_DELAY);
}

static void CheckDecode(void)
{
    /* The nibbles 1 and -2, a shift of 8, and the samples 1000 and 500 before them. */
    static const int expected[5][2] = { { 16, -32 }, { 953, 861 }, { 1406, 1681 }, { 1117, 819 }, { 1453, 1800 } };
    static const short samples[4] = { 1000, 2000, 3000, 4000 };
    unsigned char block[16] = { 0 };
    short out[28];
    int history[2], i;

    for (i = 0; i < 5; i++) {
        block[0] = (unsigned char)(i << 4 | 8);
        block[2] = 0xE1;
        history[0] = 1000;
        history[1] = 500;
        Spu_DecodeBlock(block, out, history);
        Expect("the first sample of a filter", out[0], expected[i][0]);
        Expect("the second sample of a filter", out[1], expected[i][1]);
        Expect("the history", history[0], out[27]);
    }
    memset(block, 0, sizeof(block));
    block[0] = 0x1C;
    history[0] = -1001;
    history[1] = 0;
    Spu_DecodeBlock(block, out, history);
    Expect("a negative sum: -60060 / 64, rounded down", out[0], -939);
    block[0] = 0x40;
    block[2] = 7;
    history[0] = 32767;
    history[1] = 0;
    Spu_DecodeBlock(block, out, history);
    Expect("the upper limit", out[0], 32767);
    Expect("the sample after the upper limit", out[1], 31743);
    block[0] = 13;
    block[2] = 1;
    Spu_DecodeBlock(block, out, history);
    Expect("the shift 13, which is 9", out[0], 8);

    for (i = 0; i < 256; i++) {
        int sum = Spu_GaussTable(i) + Spu_GaussTable(0xFF - i) + Spu_GaussTable(0x100 + i) + Spu_GaussTable(0x1FF - i);

        Expect("a sum in the table of the interpolation", sum >= 0x7F7F && sum <= 0x7F81, 1);
    }
    Expect("the interpolation at 0", Spu_Interpolate(samples, 0), 1991);
    Expect("the interpolation at 0x80", Spu_Interpolate(samples, 0x80), 2490);
    Expect("the interpolation at 0xFF", Spu_Interpolate(samples, 0xFF), 2984);
}

/* The samples from the key on to the maximum level. */
static int AttackTime(unsigned int adsr1)
{
    int time;

    Start(0);
    Write(SPU_VOICE_ADSR1, adsr1);
    Write(SPU_VOICE_ADSR2, 0x1F1F);
    KeyOnAndWait(1);
    for (time = 1; time < 100000; time++) {
        Render(1);
        if (Level(0) == 0x7FFF) {
            return time;
        }
    }
    return -1;
}

static void CheckEnvelope(void)
{
    static const int attack[3] = { 14336, 28672, 32767 };
    int i;

    Start(0);
    Write(SPU_KEY_ON, 1);
    for (i = 0; i < SPU_KEY_ON_DELAY; i++) {
        Render(1);
        Expect("the phase before the key on", sSpu.voices[0].phase, SPU_OFF);
    }
    for (i = 0; i < 3; i++) {
        Render(1);
        Expect("the level in a fast attack", Level(0), attack[i]);
    }
    Expect("the phase at the maximum", sSpu.voices[0].phase, SPU_DECAY);
    Write(SPU_VOICE_ADSR2, 0x0020);
    Write(SPU_KEY_OFF, 1);
    for (i = 14; i >= 0; i--) {
        Render(1);
        Expect("the level in an exponential release", Level(0), (1 << i) - 1);
    }
    Expect("the phase after the release", sSpu.voices[0].phase, SPU_OFF);

    Expect("a linear attack, shift 11", AttackTime(0x2CFF), 4681);
    Expect("a linear attack, shift 13", AttackTime(13 << 10 | 3 << 8 | 0xFF), 32768);
    Expect("an exponential attack, shift 11", AttackTime(0x8000 | 11 << 10 | 0xFF), 8191);
    Expect("an exponential attack, shift 10", AttackTime(0x8000 | 10 << 10 | 0xFF), 4094);
    Expect("an exponential attack, shift 2", AttackTime(0x8000 | 2 << 10 | 0xFF), 16);

    Start(0);
    Write(SPU_VOICE_ADSR1, 3);
    Write(SPU_VOICE_ADSR2, 0x1F << 8 | 3 << 6 | 11);
    KeyOnAndWait(1);
    Render(4);
    Expect("the first step of the decay", Level(0), 16383);
    Render(1001);
    Expect("a sustain that does not change", Level(0), 8191);
    Write(SPU_KEY_OFF, 1);
    Render(1023);
    Expect("the level before the end of a linear release", Level(0) > 0, 1);
    Render(1);
    Expect("the level at the end of a linear release", Level(0), 0);

    Start(0);
    Write(SPU_VOICE_LEFT, 0);
    Write(SPU_VOICE_LEFT, 0x8000);
    for (i = 0; i < 3; i++) {
        Render(1);
        Expect("a volume that goes up", sSpu.voices[0].volume[0].now.level, attack[i]);
    }
    Write(SPU_VOICE_LEFT, 0xA000);
    Render(1);
    Expect("a volume that goes down", sSpu.voices[0].volume[0].now.level, 16383);
}

/* A sound of two blocks that ends, and one that repeats from its second block. */
static void CheckBlocks(void)
{
    int voice = 17, base = 17 * 0x10;

    Start(0);
    PutBlock(0x3000, 4, 0, 3);
    PutBlock(0x3010, 4, 1, 3);
    Write(base + SPU_VOICE_START, 0x3000 / 8);
    Write(base + SPU_VOICE_LOOP, 0x1000 / 8);
    Write(base + SPU_VOICE_PITCH, 0x1000);
    Write(base + SPU_VOICE_ADSR1, 0xFF);
    Write(SPU_KEY_ON + 2, 1 << (voice - 16));
    Render(SPU_KEY_ON_DELAY + 52);
    Expect("the end flag before the end", (int)Spu_ReadRegister(&sSpu, SPU_ENDED + 2), 0);
    Render(1); /* two blocks have 56 samples, and the voice starts at the sample 3 */
    Expect("the end flag at the end", (int)Spu_ReadRegister(&sSpu, SPU_ENDED + 2), 2);
    Expect("the level at the end", Level(voice), 0);
    PutBlock(0x3010, 4, 7, 3);
    Write(SPU_KEY_ON + 2, 2);
    Render(SPU_KEY_ON_DELAY + 1);
    Expect("the end flag after a key on", (int)Spu_ReadRegister(&sSpu, SPU_ENDED + 2), 0);
    Render(200);
    Expect("the loop address from the block", (int)Spu_ReadRegister(&sSpu, base + SPU_VOICE_LOOP), 0x3010 / 8);
    Expect("the level in a sound that repeats", Level(voice) > 0, 1);
}

static void CheckNoise(void)
{
    unsigned int level = 0;
    int timer = 0, i, wrong = 0, changes = 0;

    Start(0);
    Write(SPU_CONTROL, 0xC000 | 6 << 10 | 1 << 8);
    for (i = 0; i < 40000; i++) {
        unsigned int before = level;

        timer -= 5;
        if (timer < 0) {
            unsigned int bit = 1 ^ (level >> 15 & 1) ^ (level >> 12 & 1) ^ (level >> 11 & 1) ^ (level >> 10 & 1);

            level = (level * 2 + bit) & 0xFFFF;
            timer += 0x20000 >> 6;
        }
        Render(1);
        wrong += sSpu.noiseLevel != level;
        changes += level != before;
    }
    Expect("the wrong levels of the noise", wrong, 0);
    Expect("the noise changes", changes > 90, 1);
}

/* An impulse with a reverb that has one echo: 8 samples for each unit of the delay, one
   unit in each all-pass part, and 19 samples in each of the two filters. */
static void CheckReverb(void)
{
    enum { DELAY = 0x40, EXPECTED = 38 + 8 * (DELAY + 2) };
    static const unsigned short values[][2] = {
        { 0, 1 }, { 1, 1 }, { 2, 0x7FFF }, { 3, 0x7FFF }, { 10, 0x200 }, { 11, 0x600 }, { 12, 0x200 - DELAY },
        { 13, 0x600 - DELAY }, { 18, 0x300 }, { 19, 0x700 }, { 26, 0x400 }, { 27, 0x800 }, { 28, 0x500 },
        { 29, 0x900 }, { 30, 0x7FFF }
    };
    unsigned char block[16] = { 0, 0, 0, 0x70 };
    int dry = 0, echo = 100, i, between = 0, right = 0;

    Start(0);
    Write(SPU_CONTROL, 0xC080);
    Spu_WriteRam(&sSpu, 0x2000, block, sizeof(block));
    PutBlock(0x2010, 0, 7, 0);
    Write(SPU_VOICE_START, 0x2000 / 8);
    Write(SPU_VOICE_PITCH, 0x1000);
    Write(SPU_VOICE_LEFT, 0x3FFF);
    Write(SPU_VOICE_RIGHT, 0x3FFF);
    Write(SPU_REVERB_VOICES, 1);
    Write(SPU_REVERB_START, (SPU_RAM_SIZE - 0x10000) / 8);
    for (i = 0; i < (int)(sizeof(values) / sizeof(values[0])); i++) {
        Write(SPU_REVERB_REGISTERS + values[i][0] * 2, values[i][1]);
    }
    Write(SPU_REVERB_LEFT, 0x7FFF);
    Write(SPU_REVERB_RIGHT, 0x7FFF);
    KeyOnAndWait(1);
    Render(1000);
    for (i = 0; i < 1000; i++) {
        if (i < 20 && sOut[i * 2] > sOut[dry * 2]) {
            dry = i;
        }
        if (i >= 100 && sOut[i * 2] > sOut[echo * 2]) {
            echo = i;
        }
        between += i >= 20 && i < EXPECTED - 38 && sOut[i * 2] != 0;
        right += i >= 20 && sOut[i * 2 + 1] != 0;
    }
    Expect("the time of the echo", abs(echo - dry - EXPECTED) <= 1, 1);
    Expect("an echo that a person can hear", sOut[echo * 2] > 1000, 1);
    Expect("the samples before the echo that are not 0", between, 0);
    Expect("the samples of the side with no reverb that are not 0", right, 0);
}

/* The volumes are 0x4000 of 0x8000, and the main volume is 0x7FFE of 0x8000. */
static void CheckCd(void)
{
    short cd[8] = { 1000, -2000, 1000, -2000, 1000, -2000, 1000, -2000 };
    unsigned char bytes[4];

    Start(0);
    Write(SPU_CD_LEFT, 0x4000);
    Write(SPU_CD_RIGHT, 0x4000);
    Spu_Render(&sSpu, sOut, cd, 1);
    Expect("the CD with its input off", sOut[0], 0);
    Write(SPU_CONTROL, 0xC001);
    Spu_Render(&sSpu, sOut, cd, 4);
    Expect("the left side of the CD", sOut[0], 499);
    Expect("the right side of the CD", sOut[1], -1000);
    Spu_ReadRam(&sSpu, 0x002, bytes, 2);
    Spu_ReadRam(&sSpu, 0x402, bytes + 2, 2);
    Expect("the left buffer of the CD", (int16_t)(bytes[0] | bytes[1] << 8), 1000);
    Expect("the right buffer of the CD", (int16_t)(bytes[2] | bytes[3] << 8), -2000);
    Render(1);
    Expect("no CD", sOut[0], 0);
}

static int Stop(const char *name)
{
    Start(0);
    if (strcmp(name, "off") == 0) {
        Write(SPU_CONTROL, 0);
        Render(1);
    } else if (strcmp(name, "interrupt") == 0) {
        Write(SPU_CONTROL, 0xC040);
    } else if (strcmp(name, "register") == 0) {
        Write(0x1A4, 0);
    } else if (strcmp(name, "memory") == 0) {
        Spu_WriteRam(&sSpu, SPU_RAM_SIZE - 8, sOut, 16);
    } else if (strcmp(name, "filter") == 0) {
        PutBlock(0x1000, 0x50, 7, 0);
        KeyOnAndWait(1);
        Render(1);
    }
    printf("ERROR: the program did not stop.\n");
    return 1;
}

int main(int argc, char **argv)
{
    if (argc == 3 && strcmp(argv[1], "stop") == 0) {
        return Stop(argv[2]);
    }
    if (argc != 2 || strcmp(argv[1], "state") != 0) {
        printf("Use: spu-test state | stop CASE\n");
        return 2;
    }
    CheckDecode();
    CheckEnvelope();
    CheckBlocks();
    CheckNoise();
    CheckReverb();
    CheckCd();
    printf("%d checks, %d errors\n", sChecks, sErrors);
    return sErrors != 0;
}
