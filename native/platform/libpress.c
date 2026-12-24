/*
 * LIBPRESS: the movie decoder, for the 5 functions that the game calls.
 *
 * A movie frame has two steps. DecDCTvlc changes the bits of the disc to codes of 16
 * bits. On the PS1 the CPU does this. DecDCTin and DecDCTout change the codes to pixels.
 * On the PS1 the chip MDEC does this.
 *
 * Sources: DecDCTvlc was read from the library code (JOB/DM.X, the VLC object). Its
 * table on the disc is that of MPEG-1 (ISO 11172-2, table B.14), which is below in our
 * own form. The arithmetic of the MDEC is that of the psx-spx document ("MDEC
 * Decompression"). That document says that its rounding is not perfect, so a pixel can
 * differ by a small number from a PS1. docs/native-plan.md has the compare.
 *
 * Only what the game uses is here: frames of version 1 and 2, and pixels of 24 bits. All
 * other uses stop the program.
 */
#include <math.h>
#include <stddef.h>
#include <string.h>

#include "common.h"
#include "interrupts.h"
#include "platform.h"

void *Psx_ResetCallback(void);

void Psx_DecDCTReset(s32 mode);
s32 Psx_DecDCTvlc(const u16 *bits, u16 *codes);
void Psx_DecDCTin(u32 *codes, s32 mode);
void Psx_DecDCTout(u8 *pixels, s32 words);
void Psx_DecDCToutCallback(InterruptHandler handler);

/* ---- From bits to codes ---- */

/* A code of an AC value: the count of zeros before it (6 bits), and the value (10 bits). */
#define CODE(run, level) ((run) << 10 | ((level) & 0x3FF))
#define CODE_END CODE(63, -512)  /* the end of a block: 0xFE00 */
#define CODE_ESCAPE CODE(31, 31) /* a mark in the table: the next 16 bits are the code */
#define DC_END 0x1FF             /* in place of a DC value: the end of the frame */

#define LONGEST 17 /* bits, with the sign */

/* The codes of one length are numbers in order: FIRST, FIRST + 1... Each has a run and
   a level. The sign is one more bit. */
static const struct {
    u8 length, first, count;
    u8 values[16][2];
} sLengths[] = {
    { 2, 3, 1, { { 0, 1 } } },
    { 3, 3, 1, { { 1, 1 } } },
    { 4, 4, 2, { { 0, 2 }, { 2, 1 } } },
    { 5, 5, 3, { { 0, 3 }, { 4, 1 }, { 3, 1 } } },
    { 6, 4, 4, { { 7, 1 }, { 6, 1 }, { 1, 2 }, { 5, 1 } } },
    { 7, 4, 4, { { 2, 2 }, { 9, 1 }, { 0, 4 }, { 8, 1 } } },
    { 8, 32, 8, { { 13, 1 }, { 0, 6 }, { 12, 1 }, { 11, 1 }, { 3, 2 }, { 1, 3 }, { 0, 5 }, { 10, 1 } } },
    { 10, 8, 8, { { 16, 1 }, { 5, 2 }, { 0, 7 }, { 2, 3 }, { 1, 4 }, { 15, 1 }, { 14, 1 }, { 4, 2 } } },
    { 12, 16, 16, { { 0, 11 }, { 8, 2 }, { 4, 3 }, { 0, 10 }, { 2, 4 }, { 7, 2 }, { 21, 1 }, { 20, 1 },
                    { 0, 9 }, { 19, 1 }, { 18, 1 }, { 1, 5 }, { 3, 3 }, { 0, 8 }, { 6, 2 }, { 17, 1 } } },
    { 13, 16, 16, { { 10, 2 }, { 9, 2 }, { 5, 3 }, { 3, 4 }, { 2, 5 }, { 1, 7 }, { 1, 6 }, { 0, 15 },
                    { 0, 14 }, { 0, 13 }, { 0, 12 }, { 26, 1 }, { 25, 1 }, { 24, 1 }, { 23, 1 }, { 22, 1 } } },
    { 14, 16, 16, { { 0, 31 }, { 0, 30 }, { 0, 29 }, { 0, 28 }, { 0, 27 }, { 0, 26 }, { 0, 25 }, { 0, 24 },
                    { 0, 23 }, { 0, 22 }, { 0, 21 }, { 0, 20 }, { 0, 19 }, { 0, 18 }, { 0, 17 }, { 0, 16 } } },
    { 15, 16, 16, { { 0, 40 }, { 0, 39 }, { 0, 38 }, { 0, 37 }, { 0, 36 }, { 0, 35 }, { 0, 34 }, { 0, 33 },
                    { 0, 32 }, { 1, 14 }, { 1, 13 }, { 1, 12 }, { 1, 11 }, { 1, 10 }, { 1, 9 }, { 1, 8 } } },
    { 16, 16, 16, { { 1, 18 }, { 1, 17 }, { 1, 16 }, { 1, 15 }, { 6, 3 }, { 16, 2 }, { 15, 2 }, { 14, 2 },
                    { 13, 2 }, { 12, 2 }, { 11, 2 }, { 31, 1 }, { 30, 1 }, { 29, 1 }, { 28, 1 }, { 27, 1 } } },
};

/* For each value of the next 17 bits: the code, and its number of bits (0: not a code). */
static struct {
    u16 code;
    u8 length;
} sCodes[1 << LONGEST];

static void AddCode(u32 bits, int length, int code)
{
    u32 first = bits << (LONGEST - length), i;

    for (i = 0; i < 1u << (LONGEST - length); i++) {
        sCodes[first + i].code = (u16)code;
        sCodes[first + i].length = (u8)length;
    }
}

static void MakeCodes(void)
{
    size_t i;
    int j;

    if (sCodes[2u << (LONGEST - 2)].length != 0) {
        return;
    }
    AddCode(1, 6, CODE_ESCAPE);
    for (i = 0; i < sizeof(sLengths) / sizeof(sLengths[0]); i++) {
        for (j = 0; j < sLengths[i].count; j++) {
            u32 bits = (u32)(sLengths[i].first + j) << 1;
            int run = sLengths[i].values[j][0], level = sLengths[i].values[j][1];

            AddCode(bits, sLengths[i].length + 1, CODE(run, level));
            AddCode(bits | 1, sLengths[i].length + 1, CODE(run, -level));
        }
    }
    AddCode(2, 2, CODE_END);
}

/* The bits come from units of 16 bits, the highest bit first. */
typedef struct {
    const u16 *next;
    u32 bits; /* the next bits are the high ones */
    int count;
} BitReader;

static u32 PeekBits(BitReader *reader, int count)
{
    while (reader->count < count) {
        reader->bits |= (u32)*reader->next++ << (16 - reader->count);
        reader->count += 16;
        if (reader->count > 32) {
            Platform_Stop("The bit reader of the movie is full. This is an error of the program.");
        }
    }
    return reader->bits >> (32 - count);
}

static u32 TakeBits(BitReader *reader, int count)
{
    u32 value = PeekBits(reader, count);

    reader->bits <<= count;
    reader->count -= count;
    return value;
}

/*
 * BITS is a frame: the first word of the codes, the scale of the values, the version, and
 * then the bits. CODES gets the first word and the codes. The low half of that word is
 * the number of the words after it. The codes after the last block are ends of blocks.
 *
 * The library can stop after a number of codes and go on in the next call. Only
 * DecDCTvlcSize sets that number, and the game does not call it.
 */
s32 Psx_DecDCTvlc(const u16 *bits, u16 *codes)
{
    BitReader reader = { NULL, 0, 0 };
    const u16 *end;
    u16 *at = codes + 2;
    int scale;

    if (bits == NULL) {
        Platform_Stop("The game called DecDCTvlc to go on with a frame. The native build does not have this yet.");
    }
    if (bits[3] >= 3) {
        Platform_Stop("The movie has a frame of version %d. The native build does not have this version yet.",
                      bits[3]);
    }
    MakeCodes();
    codes[0] = bits[0];
    codes[1] = bits[1];
    end = codes + 2 + bits[0] * 2;
    scale = bits[2] << 10;
    reader.next = bits + 4;
    for (;;) {
        u32 value = TakeBits(&reader, 10);

        if (value == DC_END) {
            break;
        }
        *at++ = (u16)(scale | value);
        do {
            u32 next = PeekBits(&reader, LONGEST);
            u16 code = sCodes[next].code;

            if (sCodes[next].length == 0 || at >= end) {
                Platform_Stop("A frame of the movie is damaged.");
            }
            TakeBits(&reader, sCodes[next].length);
            *at++ = code == CODE_ESCAPE ? (u16)TakeBits(&reader, 16) : code;
        } while (at[-1] != CODE_END);
    }
    while (at < end) {
        *at++ = CODE_END;
    }
    return 0;
}

/* ---- From codes to pixels ---- */

#define BLOCK 64
#define MACRO_SIZE 16                           /* pixels on each side */
#define MACRO_BYTES (MACRO_SIZE * MACRO_SIZE * 3)

/* The first word: the command 1, and the shape of the pixels. */
#define COMMAND_DECODE 1
#define COMMAND_15_BITS 0x08000000u /* if not set: 24 bits */
#define COMMAND_SIGNED 0x04000000u
#define COMMAND_MASK_BIT 0x02000000u

/* The table of MPEG-1 for the size of the steps, in rows. The first value is 2 here. */
static const u8 sSteps[BLOCK] = {
    2,  16, 19, 22, 26, 27, 29, 34, 16, 16, 22, 24, 27, 29, 34, 37, 19, 22, 26, 27, 29, 34, 34, 38, 22, 22, 26, 27,
    29, 34, 37, 40, 22, 26, 27, 29, 32, 35, 40, 48, 26, 27, 29, 32, 35, 40, 48, 58, 26, 27, 29, 34, 38, 46, 56, 69,
    27, 29, 35, 38, 46, 56, 69, 83,
};

static u8 sOrder[BLOCK];        /* the place of each value: a line that goes from corner to corner */
static int sWaves[8][8];        /* a cosine for each frequency and place, 13 bits */

static const u16 *sNextCode, *sCodesEnd;
static u8 sMacro[MACRO_BYTES];
static int sMacroUsed = MACRO_BYTES; /* the bytes of it that went out */

static void MakeTables(void)
{
    static const double pi = 3.14159265358979323846;
    int x = 0, y = 0, i, u;

    for (i = 0; i < BLOCK; i++) {
        sOrder[i] = (u8)(y * 8 + x);
        if ((x + y) % 2 == 0) { /* up and to the right */
            if (x == 7) {
                y++;
            } else {
                x++;
                y -= y > 0;
            }
        } else if (y == 7) {
            x++;
        } else {
            y++;
            x -= x > 0;
        }
    }
    for (u = 0; u < 8; u++) {
        for (i = 0; i < 8; i++) {
            /* The library gives a table of 16 bits to the MDEC, which uses the high 13. */
            int wave = (int)floor(32768.0 * (u == 0 ? sqrt(0.5) : cos((2 * i + 1) * u * pi / 16)));

            sWaves[u][i] = wave >> 3;
        }
    }
}

static int Limit(int value, int low, int high)
{
    return value < low ? low : value > high ? high : value;
}

static int Level(u16 code)
{
    return ((code & 0x3FF) ^ 0x200) - 0x200;
}

static u16 NextCode(void)
{
    if (sNextCode == NULL || sNextCode >= sCodesEnd) {
        Platform_Stop("The game called DecDCTout, but the movie decoder has no more codes.");
    }
    return *sNextCode++;
}

/* One step of the change from frequencies to places. It also swaps rows and columns, so
   two steps give the block in its rows. */
static void Transform(const int *from, int *to)
{
    int x, y, u;

    for (y = 0; y < 8; y++) {
        for (x = 0; x < 8; x++) {
            int sum = 0;

            for (u = 0; u < 8; u++) {
                sum += from[u * 8 + y] * sWaves[u][x];
            }
            to[y * 8 + x] = (sum + 0xFFF) >> 13;
        }
    }
}

static void DecodeBlock(int *block)
{
    int values[BLOCK] = { 0 }, half[BLOCK];
    u16 code;
    int scale, at = 0;

    do {
        code = NextCode(); /* the ends before a block are filler */
    } while (code == CODE_END);
    scale = code >> 10;
    if (scale == 0) {
        Platform_Stop("The movie has a block with the scale 0. The native build does not have this yet.");
    }
    values[0] = Limit(Level(code) * sSteps[0], -0x400, 0x3FF);
    for (;;) {
        code = NextCode();
        at += (code >> 10) + 1;
        if (at >= BLOCK) {
            break; /* CODE_END always comes here */
        }
        /* The division goes toward zero. */
        values[sOrder[at]] = Limit((Level(code) * sSteps[sOrder[at]] * scale + 4) / 8, -0x400, 0x3FF);
    }
    Transform(values, half);
    Transform(half, block);
}

static u8 Color(int value)
{
    return (u8)(Limit(value, -128, 127) + 128);
}

/* Four blocks of light, and two blocks of color for the same 16 x 16 pixels. */
static void DecodeMacro(void)
{
    int red[BLOCK], blue[BLOCK], light[4][BLOCK];
    u8 *pixel = sMacro;
    int x, y, i;

    DecodeBlock(red);
    DecodeBlock(blue);
    for (i = 0; i < 4; i++) {
        DecodeBlock(light[i]);
    }
    for (y = 0; y < MACRO_SIZE; y++) {
        for (x = 0; x < MACRO_SIZE; x++) {
            int l = light[y / 8 * 2 + x / 8][y % 8 * 8 + x % 8];
            int r = red[y / 2 * 8 + x / 2], b = blue[y / 2 * 8 + x / 2];

            /* 1.402, 0.3437, 0.7143 and 1.772 */
            *pixel++ = Color(l + ((r * 5743 + 2048) >> 12));
            *pixel++ = Color(l + ((r * -2926 + b * -1408 + 2048) >> 12));
            *pixel++ = Color(l + ((b * 7258 + 2048) >> 12));
        }
    }
}

/* The library also gives its tables to the MDEC with the mode 0. They never change. */
void Psx_DecDCTReset(s32 mode)
{
    if (mode != 0 && mode != 1) {
        Platform_Stop("The game called DecDCTReset with the mode %d. The library does not have this mode.", mode);
    }
    if (mode == 0) {
        Psx_ResetCallback();
        MakeTables();
    }
    sNextCode = NULL;
    sMacroUsed = MACRO_BYTES;
}

/* The decoder reads the codes in DecDCTout. The game does not change them before that. */
void Psx_DecDCTin(u32 *codes, s32 mode)
{
    *codes = mode & 1 ? *codes & ~COMMAND_15_BITS : *codes | COMMAND_15_BITS;
    *codes = mode & 2 ? *codes | COMMAND_MASK_BIT : *codes & ~COMMAND_MASK_BIT;
    if (*codes >> 29 != COMMAND_DECODE || (*codes & (COMMAND_15_BITS | COMMAND_SIGNED)) != 0) {
        Platform_Stop("The game gave the command 0x%08X to the movie decoder. "
                      "The native build has only pixels of 24 bits.", *codes);
    }
    /* The library sends blocks of 32 words. */
    sNextCode = (const u16 *)(codes + 1);
    sCodesEnd = sNextCode + (*codes & 0xFFFF) / 32 * 32 * 2;
    sMacroUsed = MACRO_BYTES;
}

/*
 * Give the next pixels. They come in squares of 16 x 16, so a picture that is 16 pixels
 * wide has its rows in order. The handler of DecDCToutCallback runs at the end. If the
 * game calls this function in that handler, the next handler waits for its end
 * (interrupts.h).
 */
void Psx_DecDCTout(u8 *pixels, s32 words)
{
    int left = words / 32 * 32 * 4;

    while (left > 0) {
        int part;

        if (sMacroUsed == MACRO_BYTES) {
            DecodeMacro();
            sMacroUsed = 0;
        }
        part = MACRO_BYTES - sMacroUsed < left ? MACRO_BYTES - sMacroUsed : left;
        memcpy(pixels, sMacro + sMacroUsed, (size_t)part);
        sMacroUsed += part;
        pixels += part;
        left -= part;
    }
    Interrupt_EndDma(DMA_MDEC_OUT);
}

void Psx_DecDCToutCallback(InterruptHandler handler)
{
    Interrupt_SetDmaHandler(DMA_MDEC_OUT, handler);
}
