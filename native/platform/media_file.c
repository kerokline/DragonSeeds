/*
 * The media file (media_file.h).
 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data_load.h"
#include "display.h"
#include "frame_clock.h"
#include "gpu.h"
#include "interrupts.h"
#include "media_file.h"
#include "platform.h"
#include "sound_log.h"
#include "spu.h"
#include "state_file.h"

#define BUFFER_LINES 240 /* the second frame buffer starts at this line */
#define MOVIE_WIDTH 24   /* a part of a movie picture */
#define HASH_START 0x1998u
#define CALLS_AHEAD 4    /* how far a call looks for its call in the record of the emulator */

static FILE *sFile;
static const char *sPath;
static PassRange sPictures;
static unsigned int sPass;

/* The GPU work after the last pass. */
static unsigned int sListHash, sListWords, sLoadHash, sLoads;

/* The command that the words belong to. */
static unsigned int sCommand;
static int sAt;          /* the number of the next word in the command */
static int sLength;      /* the words of the command. 0: a line that ends with a special word */
static unsigned int sImageLeft;
static int sIsMovie;
static int sMovieParts;  /* the parts of a movie picture after the last pass */

static void Write(const void *bytes, size_t size)
{
    if (fwrite(bytes, 1, size, sFile) != size) {
        Platform_Stop("The program cannot write the file %s.", sPath);
    }
}

static void WriteNumber(unsigned long long number, int size)
{
    unsigned char bytes[8];
    int i;

    for (i = 0; i < size; i++) {
        bytes[i] = (unsigned char)(number >> i * 8);
    }
    Write(bytes, (size_t)size);
}

/* The time now, in samples from the start of the program. */
static unsigned long long Now(void)
{
    return Clock_StepCount() * (SPU_RATE * 1000ull) / CLOCK_FRAMES_IN_1000_SECONDS;
}

static unsigned int Mix(unsigned int hash, unsigned int word)
{
    hash ^= word;
    hash = hash << 13 | hash >> 19;
    return hash * 5 + 0xE6546B64u;
}

/* The words of a command with this first word. */
static int CommandLength(unsigned int word)
{
    unsigned int code = word >> 24;
    int corners, textured = code >> 2 & 1;

    switch (code >> 5) {
    case 0:
        return code == 0x02 ? 3 : 1;
    case 1:
        corners = code & 8 ? 4 : 3;
        return 1 + corners * (1 + textured) + (code & 0x10 ? corners - 1 : 0);
    case 2:
        return code & 8 ? 0 : code & 0x10 ? 4 : 3;
    case 3:
        return 2 + textured + ((code & 0x18) == 0);
    case 4:
        return 4;
    case 5:
    case 6:
        return 3;
    default:
        return 1;
    }
}

static unsigned int LineInBuffer(unsigned int word, int shift, unsigned int mask)
{
    unsigned int line = word >> shift & mask;

    return (word & ~(mask << shift)) | line % BUFFER_LINES << shift;
}

/* The word with no part that has no effect, and with no difference between the frame buffers. */
static unsigned int CleanWord(unsigned int word)
{
    unsigned int code = sCommand >> 24;

    if (code >= 0xE3 && code <= 0xE4) {
        return LineInBuffer(word, 10, 0x3FF);
    }
    if (code == 0xE5) {
        return LineInBuffer(word, 11, 0x7FF);
    }
    if ((code == 0x02 && sAt == 1) || (code >> 5 == 4 && (sAt == 1 || sAt == 2))) {
        return LineInBuffer(word, 16, 0x1FF);
    }
    if (code >> 5 == 1 && (code & 4)) {
        /* The words of a corner: a color (only if shaded, and not for corner 0), a place, and a
           texture word. */
        int size = code & 0x10 ? 3 : 2;
        int at = sAt - (code & 0x10 ? 0 : 1);

        if (at % size == size - 1 && at / size >= 2) {
            return word & 0xFFFF;
        }
    }
    return word;
}

void Media_AddGpuWord(int port, unsigned int word)
{
    if (sFile == NULL || port != 0) {
        return;
    }
    if (sImageLeft > 0) {
        sImageLeft--;
        if (!sIsMovie) {
            sLoadHash = Mix(sLoadHash, word);
        }
        return;
    }
    if (sAt == 0) {
        sCommand = word;
        sLength = CommandLength(word);
    }
    if (sCommand >> 29 == 5) { /* an image */
        if (sAt > 0) {
            sLoadHash = Mix(sLoadHash, word);
        }
        if (sAt == 2) {
            unsigned int width = word & 0xFFFF, height = word >> 16;

            sIsMovie = width == MOVIE_WIDTH && height == BUFFER_LINES;
            sMovieParts += sIsMovie;
            sImageLeft = (width * height + 1) / 2;
            sLoads++;
        }
    } else if (sCommand >> 29 != 6 && sCommand != 0x01000000) {
        /* The record of the emulator does not have these two: a copy to the CPU, and a clear of
           the cache. The library writes them directly to the port. */
        sListHash = Mix(sListHash, CleanWord(word));
        sListWords++;
    }
    sAt++;
    if (sLength == 0 ? sAt > 2 && (word & 0xF000F000) == 0x50005000 : sAt == sLength) {
        sAt = 0;
    }
}

/* 1 if the pass, or one that is near it, is in the range. */
static int HasPicture(void)
{
    unsigned int pass = sPass > MEDIA_NEAR ? sPass - MEDIA_NEAR : 1;

    for (; pass <= sPass + MEDIA_NEAR; pass++) {
        if (State_IsInRange(&sPictures, pass)) {
            return 1;
        }
    }
    return 0;
}

static void WritePicture(void)
{
    static DisplayPicture picture;
    const GpuDisplay *display = Gpu_GetDisplay();
    int bits = display->mode & 0x10 ? 24 : 16;
    int x, y;

    Display_Read(&picture);
    Write("PICT", 4);
    WriteNumber(sPass, 4);
    WriteNumber(display->on ? 1 : 0, 4);
    WriteNumber((unsigned int)picture.width, 4);
    WriteNumber((unsigned int)picture.height, 4);
    WriteNumber((unsigned int)bits, 4);
    for (y = 0; y < picture.height; y++) {
        unsigned char line[DISPLAY_WIDTH_MAX * 3];

        if (bits == 24) {
            Write(picture.pixels[y], (size_t)picture.width * 3);
            continue;
        }
        for (x = 0; x < picture.width; x++) {
            const unsigned char *part = picture.pixels[y][x];
            unsigned int pixel = part[0] >> 3 | (unsigned int)(part[1] >> 3) << 5 | (unsigned int)(part[2] >> 3) << 10;

            line[x * 2] = (unsigned char)pixel;
            line[x * 2 + 1] = (unsigned char)(pixel >> 8);
        }
        Write(line, (size_t)picture.width * 2);
    }
}

/* The times of the emulator (Media_FollowTimes), in samples. A call has the length of its name. */
typedef struct {
    unsigned long long time;
    int isCall;
    char name[32];
} EmulatorTime;

static EmulatorTime *sTimes;
static int sTimeCount, sNextPass, sNextCall;
static long long sTimeMove; /* the time here less the time of the emulator, at the end of the movie */
static long sLate = MEDIA_LATE;
static int sFollows;        /* the logo movie was there, and it ended */

static unsigned long long ReadNumber(FILE *file, const char *path, int size)
{
    unsigned char bytes[8];
    unsigned long long number = 0;
    int i;

    if (fread(bytes, 1, (size_t)size, file) != (size_t)size) {
        Platform_Stop("The file %s is not complete.", path);
    }
    for (i = 0; i < size; i++) {
        number |= (unsigned long long)bytes[i] << i * 8;
    }
    return number;
}

static void SkipBytes(FILE *file, const char *path, long size)
{
    if (fseek(file, size, SEEK_CUR) != 0) {
        Platform_Stop("The program cannot read the file %s.", path);
    }
}

static size_t NameLength(const char *text)
{
    return strcspn(text, "(");
}

int Media_FollowTimes(const char *path, const char *late)
{
    FILE *file = fopen(path, "rb");
    char kind[17] = { 0 };
    int room = 0;

    if (late != NULL) {
        char *end;

        sLate = strtol(late, &end, 10);
        if (end == late || *end != '\0' || sLate < 1 || sLate > 100) {
            return 0;
        }
    }
    if (file == NULL) {
        Platform_Stop("The program cannot read the file %s: %s.", path, strerror(errno));
    }
    if (fread(kind, 1, 16, file) != 16 || memcmp(kind, "DSMEDIA1", 8) != 0 || memcmp(kind + 8, gGame->disc, 2) != 0 ||
        memcmp(kind + 12, "emu", 3) != 0) {
        Platform_Stop("The file %s is not a media file of the emulator for this disc.", path);
    }
    while (fread(kind, 1, 4, file) == 4 && memcmp(kind, "ENDS", 4) != 0) {
        EmulatorTime *next;

        if (memcmp(kind, "PICT", 4) == 0) {
            unsigned long long width, height, bits;

            SkipBytes(file, path, 8);
            width = ReadNumber(file, path, 4);
            height = ReadNumber(file, path, 4);
            bits = ReadNumber(file, path, 4);
            SkipBytes(file, path, (long)(width * height * bits / 8));
            continue;
        }
        if (sTimeCount == room) {
            room = room * 2 + 1024;
            sTimes = realloc(sTimes, (size_t)room * sizeof(*sTimes));
            if (sTimes == NULL) {
                Platform_Stop("The computer does not have sufficient memory for the file %s.", path);
            }
        }
        next = &sTimes[sTimeCount++];
        memset(next, 0, sizeof(*next));
        if (memcmp(kind, "PASS", 4) == 0) {
            SkipBytes(file, path, 4);
            next->time = ReadNumber(file, path, 8);
            SkipBytes(file, path, 16);
        } else if (memcmp(kind, "CALL", 4) == 0) {
            char text[256] = { 0 };
            unsigned long long length;

            next->isCall = 1;
            next->time = ReadNumber(file, path, 8);
            length = ReadNumber(file, path, 4);
            if (length >= sizeof(text) || fread(text, 1, (size_t)length, file) != length ||
                NameLength(text) >= sizeof(next->name)) {
                Platform_Stop("The file %s has a sound call that is not correct.", path);
            }
            memcpy(next->name, text, NameLength(text));
        } else {
            Platform_Stop("The file %s is damaged.", path);
        }
    }
    fclose(file);
    return 1;
}

/* Wait until the time of the emulator, but not in an interrupt: no step can occur there. A step is
   a full vertical blank, and most passes come at the same part of one. So the difference is near a
   full number of steps, and the limit of one and a half steps (MEDIA_LATE) does not depend on
   small changes. */
static void WaitUntil(unsigned long long time)
{
    const long long step = SPU_RATE * 1000ll / CLOCK_FRAMES_IN_1000_SECONDS;

    while (sFollows && sMovieParts == 0 && Interrupt_CanOccur() &&
           (long long)Now() + step * sLate / 4 <= (long long)time + sTimeMove) {
        Clock_Step();
    }
}

/* A pass looks for the next pass in the file. The movie has its own clock, the disc, so the program
   does not wait in it. The last pass with a part of the movie sets the start. */
static void FollowPass(void)
{
    while (sNextPass < sTimeCount && sTimes[sNextPass].isCall) {
        sNextPass++;
    }
    if (sNextPass == sTimeCount) {
        return;
    }
    if (sMovieParts > 0) {
        sTimeMove = (long long)Now() - (long long)sTimes[sNextPass].time;
        sFollows = 1;
        sMovieParts = 0;
    }
    WaitUntil(sTimes[sNextPass++].time);
}

/* A call looks for the next call with its name. It can be in another pass, because a command of the
   memory card can end one vertical blank sooner or later. The record has no line for some calls of
   the native library, and they do not wait. */
static void FollowCall(const char *text)
{
    size_t length = NameLength(text);
    int i, calls = 0;

    for (i = sNextCall; i < sTimeCount && calls < CALLS_AHEAD; i++) {
        if (!sTimes[i].isCall) {
            continue;
        }
        calls++;
        if (strlen(sTimes[i].name) == length && memcmp(sTimes[i].name, text, length) == 0) {
            sNextCall = i + 1;
            WaitUntil(sTimes[i].time);
            return;
        }
    }
}

static void WriteCall(const char *text)
{
    if (sFile == NULL) {
        return;
    }
    FollowCall(text);
    Write("CALL", 4);
    WriteNumber(Now(), 8);
    WriteNumber(strlen(text), 4);
    Write(text, strlen(text));
}

int Media_Open(const char *path, const char *passes)
{
    char disc[4] = { 0 };

    if (!State_ReadRange(passes, &sPictures)) {
        return 0;
    }
    sPath = path;
    sFile = fopen(path, "wb");
    if (sFile == NULL) {
        Platform_Stop("The program cannot write the file %s: %s.", path, strerror(errno));
    }
    sListHash = sLoadHash = HASH_START;
    memcpy(disc, gGame->disc, 2);
    Write("DSMEDIA1", 8);
    Write(disc, 4);
    Write("nat", 4);
    Sound_SetLogFunction(WriteCall);
    return 1;
}

void Media_NextPass(void)
{
    if (sFile == NULL) {
        return;
    }
    sPass++;
    FollowPass();
    Write("PASS", 4);
    WriteNumber(sPass, 4);
    WriteNumber(Now(), 8);
    WriteNumber(sListHash, 4);
    WriteNumber(sListWords, 4);
    WriteNumber(sLoadHash, 4);
    WriteNumber(sLoads, 4);
    sListHash = sLoadHash = HASH_START;
    sListWords = sLoads = 0;
    if (HasPicture()) {
        WritePicture();
    }
}

void Media_Close(void)
{
    if (sFile == NULL) {
        return;
    }
    Write("ENDS", 4);
    if (fclose(sFile) != 0) {
        Platform_Stop("The program cannot write the file %s.", sPath);
    }
    sFile = NULL;
}
