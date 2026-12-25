/*
 * The test of the movie part: cd_stream.c and libpress.c.
 *
 *   movie-test state                Check the decoder with invented frames.
 *   movie-test stop CASE            Do something that must stop the program.
 *   movie-test record RECORD DISC   Decode the movie on the disc of the player, and
 *                                   compare the codes of each frame with a record of the
 *                                   emulator (tools/native/picture_record.lua, with
 *                                   DS_END=loading).
 *   movie-test frames FOLDER DISC   Write each frame of the movie as a picture (PPM).
 *                                   These are game data: keep them in build/.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.h"
#include "disc_image.h"
#include "interrupts.h"
#include "platform.h"
#include "sound.h"
#include "sound_log.h"
#include "test_disc.h"

#define MOVIE "\\AV\\J_BF.STR;1"
#define FRAME_COUNT 70
#define WIDTH 320
#define HEIGHT 240
#define SLOTS 32
#define SQUARE (16 * 16 * 3) /* the bytes of 16 x 16 pixels */

int Psx_EnterCriticalSection(void);
void *Psx_CdIntToPos(int sector, unsigned char *position);
int Psx_CdControl(int command, const unsigned char *param, unsigned char *result);
int Psx_DsInit(void);
void Psx_StSetRing(void *ring, u32 slots);
void Psx_StUnSetRing(void);
void Psx_StSetStream(u32 mode, u32 first, u32 end, void (*ready)(void), void (*atEnd)(void));
s32 Psx_StFreeRing(void *data);
s32 Psx_StGetNext(void **data, u32 **header);
s32 Psx_CdRead2(s32 mode);
void Psx_DecDCTReset(s32 mode);
s32 Psx_DecDCTvlc(const u16 *bits, u16 *codes);
void Psx_DecDCTin(u32 *codes, s32 mode);
void Psx_DecDCTout(u8 *pixels, s32 words);
void Psx_DecDCToutCallback(InterruptHandler handler);

static int sErrors;
static u32 sRing[SLOTS * DISC_SECTOR_SIZE / 4];
static u32 sCodes[0x10000];

static void Expect(const char *name, u32 is, u32 expected)
{
    if (is != expected) {
        printf("ERROR: %s is 0x%X. It must be 0x%X.\n", name, is, expected);
        sErrors++;
    }
}

/* ------------------------------------------------------------ state */

/* Write bits, the highest one first, to units of 16 bits. */
static u16 sBits[256];
static int sBitCount;

static void PutBits(u32 value, int count)
{
    while (count-- > 0) {
        if (value >> count & 1) {
            sBits[sBitCount / 16] |= (u16)(0x8000 >> sBitCount % 16);
        }
        sBitCount++;
    }
}

static void StartFrame(int words, int version)
{
    memset(sBits, 0, sizeof(sBits));
    sBits[0] = (u16)words;
    sBits[1] = 0x3800;
    sBits[2] = 1; /* the scale */
    sBits[3] = (u16)version;
    sBitCount = 64;
}

static int sCalls, sInCall;

/* The game does the same: it asks for the next part in the handler. */
static void PartIsReady(void)
{
    static u8 next[SQUARE];

    Expect("a handler in a handler", (u32)sInCall, 0);
    sInCall = 1;
    if (++sCalls < 2) {
        Psx_DecDCTout(next, SQUARE / 4);
        Expect("the handlers in the handler", (u32)sCalls, 1);
        Expect("the second square", next[0], 128);
    }
    sInCall = 0;
}

static int CheckState(void)
{
    static u8 pixels[SQUARE];
    static const int dc[12] = { 80, -40, 200, 200, 200, -200, 0, 0, 0, 0, 0, 0 };
    u16 *codes = (u16 *)sCodes;
    int i;

    /* The codes: a short one with each sign, a long one, the escape and the end. */
    StartFrame(32, 2);
    PutBits(0x3FF, 10);     /* DC -1 */
    PutBits(6, 3);          /* 0, 1 */
    PutBits(7, 3);          /* 0, -1 */
    PutBits(0x10 << 1, 17); /* 1, 18 */
    PutBits(1, 6);
    PutBits(0x1234, 16);
    PutBits(2, 2);
    PutBits(0x1FF, 10);
    memset(sCodes, 0xAA, 1024);
    Psx_DecDCTvlc(sBits, codes);
    Expect("the first word", sCodes[0], 0x38000020);
    Expect("the DC code", codes[2], 0x07FF);
    Expect("the code 0, 1", codes[3], 0x0001);
    Expect("the code 0, -1", codes[4], 0x03FF);
    Expect("the code 1, 18", codes[5], 0x0412);
    Expect("the escape", codes[6], 0x1234);
    for (i = 7; i < 2 + 64; i++) {
        Expect("an end", codes[i], 0xFE00);
    }
    Expect("the code after the frame", codes[2 + 64], 0xAAAA);

    /* Two squares of flat blocks. A DC value of 4 is one step of the light. */
    StartFrame(32, 2);
    for (i = 0; i < 12; i++) {
        PutBits((u32)dc[i] & 0x3FF, 10);
        PutBits(2, 2);
    }
    PutBits(0x1FF, 10);
    Psx_DecDCTvlc(sBits, codes);
    Psx_DecDCTReset(0);
    Psx_DecDCToutCallback(PartIsReady);
    Psx_DecDCTin(sCodes, 3);
    Expect("the command", sCodes[0], 0x32000020);
    Psx_DecDCTout(pixels, SQUARE / 4);
    Expect("the handlers", (u32)sCalls, 2);
    /* The light is 50, the red part 20 and the blue part -10. */
    Expect("the red", pixels[0], 128 + 50 + 28);
    Expect("the green", pixels[1], 128 + 50 - 11);
    Expect("the blue", pixels[2], 128 + 50 - 18);
    Expect("the red of the last block", pixels[SQUARE - 3], 128 - 50 + 28);

    if (sErrors == 0) {
        printf("The movie decoder is correct for the invented frames.\n");
    }
    return sErrors != 0;
}

/* ------------------------------------------------------------ stop */

static int CheckStop(const char *name)
{
    static u8 pixels[SQUARE];
    void *data;
    u32 *header;

    Psx_DecDCTReset(0);
    if (strcmp(name, "version") == 0) {
        StartFrame(32, 3);
        Psx_DecDCTvlc(sBits, (u16 *)sCodes);
    } else if (strcmp(name, "damaged") == 0) {
        StartFrame(32, 2); /* the DC value 0, and then 17 bits that are no code */
        Psx_DecDCTvlc(sBits, (u16 *)sCodes);
    } else if (strcmp(name, "no-codes") == 0) {
        Psx_DecDCTout(pixels, SQUARE / 4);
    } else if (strcmp(name, "interrupts-off") == 0) {
        Psx_StSetRing(sRing, SLOTS);
        Psx_EnterCriticalSection();
        Psx_StGetNext(&data, &header);
    } else if (strcmp(name, "mode") == 0) {
        Psx_CdRead2(0x80);
    }
    printf("ERROR: the program did not stop in the case %s.\n", name);
    return 1;
}

/* ------------------------------------------------------------ the movie of the disc */

static void StartMovie(const char *disc)
{
    static const unsigned char mode[4] = { 0x80 };
    unsigned char position[4] = { 0 };
    DiscFile file;

    Disc_Open(disc);
    /* The movie has sound. As in the program, the sound chip takes its samples in each vertical
       blank. If not, they fill the buffer of xa.c, and the program stops. */
    Sound_Start();
    Psx_DsInit();
    if (!Disc_FindFile(MOVIE, &file)) {
        Platform_Stop("The disc has no movie.");
    }
    Psx_DecDCTReset(0);
    Psx_StSetRing(sRing, SLOTS);
    Psx_StSetStream(1, 1, 0xFFFFFFFF, NULL, NULL);
    Psx_CdIntToPos(file.sector, position);
    Psx_CdControl(2, position, NULL);
    Psx_CdControl(0xE, mode, NULL);
    Psx_CdRead2(0x1C0);
}

/* Put the codes of the next frame in sCodes. The result is its number. */
static u32 NextFrame(void)
{
    void *data;
    u32 *header, number;
    int i;

    for (i = 0; Psx_StGetNext(&data, &header) != 0; i++) {
        if (i == 1000) {
            Platform_Stop("The next frame of the movie does not come.");
        }
    }
    number = header[2];
    Expect("the size of the frame", header[4], HEIGHT << 16 | WIDTH);
    Psx_DecDCTvlc(data, (u16 *)sCodes);
    Expect("the result of StFreeRing", (u32)Psx_StFreeRing(data), 0);
    return number;
}

static u32 Checksum(void)
{
    u32 hash = 0, i;

    for (i = 0; i <= (sCodes[0] & 0xFFFF); i++) {
        hash = (hash << 5 | hash >> 27) ^ sCodes[i];
    }
    return hash;
}

static int CheckRecord(const char *path, const char *disc)
{
    static char line[0x40000];
    FILE *file = fopen(path, "r");
    u32 frames = 0;

    if (file == NULL) {
        printf("ERROR: the program cannot open %s.\n", path);
        return 1;
    }
    StartMovie(disc);
    while (fgets(line, sizeof(line), file) != NULL) {
        u32 count, hash;

        if (sscanf(line, "codes %x %x", &count, &hash) == 2) {
            Expect("the number of the frame", NextFrame(), ++frames);
            Expect("the count of the codes", sCodes[0] & 0xFFFF, count);
            Expect("the checksum of the codes", Checksum(), hash);
        }
    }
    fclose(file);
    printf("movie: %u frames, %d errors.\n", frames, sErrors);
    return frames == 0 || sErrors != 0;
}

static int WriteFrames(const char *folder, const char *disc)
{
    static u8 column[16 * HEIGHT * 3], picture[HEIGHT][WIDTH][3];
    int frame, x, y;

    StartMovie(disc);
    for (frame = 1; frame <= FRAME_COUNT; frame++) {
        char path[1024];
        FILE *out;

        NextFrame();
        Psx_DecDCTin(sCodes, 3);
        for (x = 0; x < WIDTH; x += 16) {
            Psx_DecDCTout(column, sizeof(column) / 4);
            for (y = 0; y < HEIGHT; y++) {
                memcpy(picture[y][x], column + y * 16 * 3, 16 * 3);
            }
        }
        snprintf(path, sizeof(path), "%s/frame-%02d.ppm", folder, frame);
        out = fopen(path, "wb");
        if (out == NULL) {
            Platform_Stop("The program cannot write the file %s.", path);
        }
        fprintf(out, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
        fwrite(picture, sizeof(picture), 1, out);
        fclose(out);
    }
    return sErrors != 0;
}

int main(int argc, char **argv)
{
    TakeDisc(&argc, &argv);
    if (argc == 2 && strcmp(argv[1], "state") == 0) {
        return CheckState();
    }
    if (argc == 3 && strcmp(argv[1], "stop") == 0) {
        return CheckStop(argv[2]);
    }
    if (argc == 4 && strcmp(argv[1], "record") == 0) {
        return CheckRecord(argv[2], argv[3]);
    }
    if (argc == 4 && strcmp(argv[1], "frames") == 0) {
        return WriteFrames(argv[2], argv[3]);
    }
    fputs("Use one of these commands:\n"
          "    movie-test us|jp state\n"
          "    movie-test us|jp stop CASE\n"
          "    movie-test us|jp record RECORD DISC\n"
          "    movie-test us|jp frames FOLDER DISC\n", stderr);
    return 2;
}
