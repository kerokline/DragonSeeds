/*
 * The test of the CD part: disc_image.c, libcd.c and libapi.c.
 *
 *   files-test state FILE           Make a small disc with invented files in FILE,
 *                                   and check the functions with it.
 *   files-test stop CASE FILE       Do something that must stop the program.
 *   files-test record RECORD DISC   Do the calls of a record from the emulator
 *                                   (tools/native/files_record.lua) with the disc of
 *                                   the player, and compare each result.
 *   files-test disc LIST DISC       Read each file of the disc with CdRead, and compare
 *                                   its SHA-1 with LIST. This command makes LIST:
 *                                   python tools/disc.py ls --hash DISC
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data_load.h"
#include "disc_image.h"
#include "frame_clock.h"
#include "overlay.h"
#include "platform.h"
#include "ps1_addr.h"
#include "sha1.h"
#include "sound_log.h"
#include "test_disc.h"

typedef struct {
    unsigned char position[4];
    unsigned int size;
    char name[16];
} File;

int Psx_VSync(int mode);
int Psx_EnterCriticalSection(void);
int Psx_open(const char *name, int mode);
void *Psx_CdIntToPos(int sector, unsigned char *position);
int Psx_CdPosToInt(const unsigned char *position);
int Psx_CdSync(int mode, unsigned char *result);
int Psx_CdControl(int command, const unsigned char *param, unsigned char *result);
int Psx_CdControlB(int command, const unsigned char *param, unsigned char *result);
int Psx_CdSearchFile(File *file, const char *name);
int Psx_CdRead(int sectors, void *buffer, int mode);
int Psx_CdReadSync(int mode, unsigned char *result);
int Psx_DsInit(void);
int Psx_DsControl(int command, const unsigned char *param, unsigned char *result);
int Psx_DsControlB(int command, const unsigned char *param, unsigned char *result);
int Psx_DsSystemStatus(void);
typedef void (*DsCallback)(unsigned char status, intptr_t answer);
int Psx_DsCommand(int command, const unsigned char *param, DsCallback callback, int retries);
int Psx_DsPacket(int mode, const unsigned char *position, int command, DsCallback callback, int retries);
int Psx_DsMix(const unsigned char *volume);
void Psx_DsFlush(void);
int Psx_DsGetToc(unsigned char *toc);

#define SECTOR 2048
#define RAW 2352
#define DISC_SECTORS 200
#define CHUNK 512 /* sectors in one read: it must end before the timeout */

static int sErrors;
static unsigned char sBuffer[CHUNK * SECTOR];

static void Expect(const char *name, int is, int expected)
{
    if (is != expected) {
        printf("ERROR: %s is %d. It must be %d.\n", name, is, expected);
        sErrors++;
    }
}

/* ------------------------------------------------------------ the invented overlays */

/* This test has no game data. So it has the tables and the fill of data_load.h itself:
   the fill keeps the name of the image. The SHA-1 of dm is that of the invented file. */
static char sDmSha1[41];
static const DataTable sDmTable = { .image = "dm", .image_sha1 = sDmSha1 };
static const DataTable sO1Table = { .image = "o1", .image_sha1 = "0000000000000000000000000000000000000000" };
static const DataTable *const sTables[] = { &sDmTable, &sO1Table };
static const char *const sImages[] = { "exe", "dm", "o1" };
static const GameSet sGame = { .tables = sTables, .table_count = 2, .images = sImages, .image_count = 3 };
const GameSet *gGame = &sGame;

static int sFills;
static const char *sFilled = "";

void Data_FillImage(const char *image)
{
    sFills++;
    sFilled = image;
}

#define DM_SECTOR 160
#define DM_SIZE 3000
#define O1_SECTOR 170

/* ------------------------------------------------------------ the invented disc */

static unsigned char sImage[DISC_SECTORS][RAW];

static unsigned char Bcd(int value) { return (unsigned char)(value / 10 * 16 + value % 10); }

static void Put32(unsigned char *to, unsigned int value)
{
    int i;

    for (i = 0; i < 4; i++) {
        to[i] = (unsigned char)(value >> 8 * i);
    }
}

static unsigned char *AddEntry(unsigned char *to, const char *name, size_t length, int sector, unsigned int size)
{
    to[0] = (unsigned char)((33 + length + 1) & ~1u);
    Put32(to + 2, (unsigned int)sector);
    Put32(to + 10, size);
    to[32] = (unsigned char)length;
    memcpy(to + 33, name, length);
    return to + to[0];
}

static unsigned char *AddFolder(unsigned char *to, const char *name, size_t length, int sector, int parent)
{
    to[0] = (unsigned char)length;
    Put32(to + 2, (unsigned int)sector);
    to[6] = (unsigned char)parent;
    memcpy(to + 8, name, length);
    return to + 8 + ((length + 1) & ~1u);
}

static unsigned char Pattern(int sector, int at) { return (unsigned char)(sector * 31 + at * 7 + (at >> 8)); }

/* Sectors 16 to 21 hold the file system. Each other sector has a pattern. */
static void MakeDisc(const char *path)
{
    unsigned char *data[6], *at;
    FILE *file = fopen(path, "wb");
    int i, j;

    for (i = 0; i < DISC_SECTORS; i++) {
        int time = i + 150;

        memset(sImage[i] + 1, 0xFF, 10);
        sImage[i][12] = Bcd(time / 4500);
        sImage[i][13] = Bcd(time / 75 % 60);
        sImage[i][14] = Bcd(time % 75);
        sImage[i][15] = 2;
        for (j = 0; j < SECTOR; j++) {
            sImage[i][24 + j] = i >= 16 && i <= 21 ? 0 : Pattern(i, j);
        }
    }
    for (i = 0; i < 6; i++) {
        data[i] = sImage[16 + i] + 24;
    }
    memcpy(data[0] + 1, "CD001", 5);
    Put32(data[0] + 0x8C, 17);
    at = AddFolder(data[1], "", 1, 18, 1);
    at = AddFolder(at, "ONE", 3, 19, 1);
    at = AddFolder(at, "TWO", 3, 20, 2); /* in ONE */
    AddFolder(at, "JOB", 3, 21, 1);
    for (i = 2; i < 6; i++) {
        at = AddEntry(data[i], "", 1, 16 + i, SECTOR);
        at = AddEntry(at, "\1", 1, 18, SECTOR);
        if (i == 2) {
            at = AddEntry(at, "A.DAT;1", 7, 30, 5000);
            AddEntry(at, "LONGNAME.DAT;1", 14, 40, 1);
        } else if (i == 3) {
            AddEntry(at, "B.DAT;1", 7, 50, 100 * SECTOR);
        } else if (i == 4) {
            AddEntry(at, "C.DAT;1", 7, 60, 10);
        } else {
            at = AddEntry(at, "DM.X;1", 6, DM_SECTOR, DM_SIZE);
            AddEntry(at, "O1.X;1", 6, O1_SECTOR, 10);
        }
    }
    if (file == NULL || fwrite(sImage, sizeof(sImage), 1, file) != 1 || fclose(file) != 0) {
        printf("ERROR: the test cannot write %s.\n", path);
        exit(1);
    }
}

/* ------------------------------------------------------------ state */

static void ExpectFile(const char *path, int sector, unsigned int size, const char *name)
{
    File file;

    memset(&file, 0xAA, sizeof(file));
    Expect(path, Psx_CdSearchFile(&file, path), sector != 0);
    if (sector != 0) {
        Expect("the position of the file", Psx_CdPosToInt(file.position), sector);
        Expect("the size of the file", (int)file.size, (int)size);
        Expect("the name of the file", strcmp(file.name, name), 0);
    }
}

static void ExpectData(int sector, int count)
{
    int i;

    for (i = 0; i < count * SECTOR; i++) {
        if (sBuffer[i] != Pattern(sector + i / SECTOR, i % SECTOR)) {
            printf("ERROR: byte %d of the read at sector %d is not correct.\n", i, sector);
            sErrors++;
            return;
        }
    }
}

static void Seek(int sector)
{
    unsigned char position[4] = { 0 };

    Psx_CdIntToPos(sector, position);
    Expect("the result of the seek", Psx_CdControl(0x15, position, NULL), 1);
}

/* The overlay gets its values when the last sector is there, at each load. */
static void CheckOverlay(void)
{
    unsigned char *place;
    Sha1 sha;
    int i;

    Overlay_Start();
    place = PS1_ADDR(Version_Get()->overlay_address);
    for (i = 0; i < DM_SIZE; i++) {
        sBuffer[i] = Pattern(DM_SECTOR + i / SECTOR, i % SECTOR);
    }
    Sha1Start(&sha);
    Sha1Add(&sha, sBuffer, DM_SIZE);
    Sha1End(&sha, sDmSha1);
    for (i = 1; i <= 2; i++) {
        Seek(DM_SECTOR);
        Expect("the read of an overlay", Psx_CdRead(2, place, 0x80), 1);
        Expect("the fills before the end of the read", sFills, i - 1);
        Expect("the wait for an overlay", Psx_CdReadSync(0, NULL), 0);
        Expect("the fills after the read", sFills, i);
        Expect("the image of the fill", strcmp(sFilled, "dm"), 0);
        Expect("the bytes of the overlay", memcmp(place, sBuffer, DM_SIZE), 0);
    }
    /* The same file at another place is not a load of an overlay. */
    Seek(DM_SECTOR);
    Psx_CdRead(2, sBuffer, 0x80);
    Psx_CdReadSync(0, NULL);
    Expect("the fills after a read to another place", sFills, 2);
}

/* ---- The queue of LIBDS and the sound of the CD ---- */

static int sAnswers, sPlace;
static unsigned char sLastAnswer[8];

static void TakeAnswer(unsigned char status, intptr_t answer)
{
    Expect("the status in a callback", status, 2);
    memcpy(sLastAnswer, (const void *)answer, 8);
    sPlace = Psx_CdPosToInt(sLastAnswer + 5);
    sAnswers++;
}

static void Steps(int count)
{
    while (count-- > 0) {
        Clock_Step();
    }
}

static int StepsToReady(void)
{
    int count = 0;

    while (Psx_DsSystemStatus() != 1 && count < 100) {
        Clock_Step();
        count++;
    }
    return count;
}

/* The position of the drive, from a command in the queue. */
static int Place(void)
{
    int before = sAnswers;

    Expect("the command for the position", Psx_DsCommand(0x11, NULL, TakeAnswer, 0) != 0, 1);
    Expect("the callbacks at once", sAnswers, before);
    Clock_Step();
    Expect("the callbacks after a frame", sAnswers, before + 1);
    return sPlace;
}

static void CheckSound(void)
{
    static const unsigned char filter[4] = { 1, 3 }, volume[4] = { 90, 0, 90, 0 }, mode[4] = { 0xC8 };
    unsigned char position[4] = { 0 }, answer[8];
    FILE *log = tmpfile();
    char line[100] = "";
    int i, first, number;

    if (log != NULL) {
        Sound_SetLog(log);
    }
    Expect("the state before the sound", Psx_DsSystemStatus(), 1);
    Expect("the result of DsMix", Psx_DsMix(volume), 1);
    if (log != NULL) {
        rewind(log);
        Expect("a line for DsMix", fgets(line, sizeof(line), log) != NULL && strstr(line, "DsMix(90, 0, 90, 0)") != NULL, 1);
        fseek(log, 0, SEEK_END);
    }
    /* The queue has 8 places. A command that is not complete keeps its place. */
    first = Psx_DsCommand(1, NULL, TakeAnswer, 0);
    Expect("the state with a command", Psx_DsSystemStatus(), 2);
    for (i = 1; i < 8; i++) {
        Expect("the number of a command", Psx_DsCommand(1, NULL, TakeAnswer, 0), first + i);
    }
    Expect("a command for a full queue", Psx_DsCommand(1, NULL, TakeAnswer, 0), 0);
    Steps(3);
    Expect("the callbacks after three frames", sAnswers, 3);
    Psx_CdIntToPos(100, position);
    Expect("a packet with 3 free places", Psx_DsPacket(0xC8, position, 0x1B, NULL, -1), 0);
    Clock_Step();
    Expect("a packet with 4 free places", Psx_DsPacket(0xC8, position, 0x1B, NULL, -1) != 0, 1);
    Psx_DsFlush();
    Expect("the state after DsFlush", Psx_DsSystemStatus(), 1);
    Steps(5);
    Expect("the callbacks after DsFlush", sAnswers, 4);

    /* The start of a track, as Snd_PlayXa does it. The speed goes from single (or no
       speed) to double, so LIBDS waits. */
    Psx_DsControl(0xE, (const unsigned char *)"\0", NULL);
    Psx_DsControl(0xD, filter, NULL);
    Expect("the packet for a sound", Psx_DsPacket(0xC8, position, 0x1B, NULL, -1) != 0, 1);
    Expect("the frames to the start", StepsToReady(), 4 + 3 + 1);
    first = Place();
    Steps(29);
    number = Place();
    Expect("the sectors of 30 frames", number - first == 75 || number - first == 76, 1);
    Psx_DsControl(1, NULL, answer);
    Expect("the status in a sound", answer[0], 0x22);
    /* A new packet goes back to the start. The speed does not change. */
    Psx_DsPacket(0xC8, position, 0x1B, NULL, -1);
    Expect("the frames to a new start", StepsToReady(), 4 + 1);
    Expect("the place after a new start", Place() < first + 5, 1);
    /* The end. The position does not move. */
    Psx_DsCommand(9, NULL, NULL, -1);
    Clock_Step();
    first = Place();
    Steps(10);
    Expect("the place after a pause", Place(), first);
    /* The sound goes on from the same place with no new position. */
    Psx_DsCommand(0x1B, NULL, NULL, -1);
    StepsToReady();
    i = Place() - first; /* each question takes a frame of 2 or 3 sectors */
    Expect("the place after the sound goes on", i >= 0 && i <= 8, 1);
    /* The game gives a mode as the position (Snd_ResumeXa). The drive refuses it, and the
       sound goes on from the place of the pause. */
    Steps(20);
    Psx_DsCommand(9, NULL, NULL, -1);
    Clock_Step();
    first = Place();
    Steps(10);
    number = Psx_DsCommand(0x1B, mode, NULL, -1);
    Expect("the number after a position that is not a time", Psx_DsCommand(1, NULL, NULL, -1), number + 1);
    StepsToReady();
    i = Place() - first; /* each question takes a frame of 2 or 3 sectors */
    Expect("the place after a position that is not a time", i >= 0 && i <= 8, 1);
    Psx_DsControl(9, NULL, answer);
    Expect("the status after the end", answer[0], 0x02);
    /* A pointer to a position puts it in the queue first. */
    first = Psx_DsCommand(0x1B, position, NULL, -1);
    Expect("the number after a position", Psx_DsCommand(9, NULL, NULL, -1), first + 1);
    StepsToReady();
    /* A file read ends a sound. */
    Psx_DsControl(0xE, mode, NULL);
    Psx_DsCommand(0x1B, position, NULL, -1);
    StepsToReady();
    Seek(50);
    Psx_CdRead(5, sBuffer, 0x80);
    Expect("the read after a sound", Psx_CdReadSync(0, NULL), 0);
    ExpectData(50, 5);
    Sound_SetLog(NULL);
    if (log != NULL) {
        fclose(log);
    }
}

static int CheckState(const char *path)
{
    static const unsigned char mode[4] = { 0x80 };
    unsigned char toc[8], answer[8], position[4] = { 1, 2, 3, 4 };
    unsigned int start;
    int i;

    MakeDisc(path);
    Disc_Open(path);
    Expect("the result of DsInit", Psx_DsInit(), 1);
    Expect("the number of sectors", Disc_SectorCount(), DISC_SECTORS);

    /* The positions. */
    Psx_CdIntToPos(0, position);
    Expect("the position of sector 0", memcmp(position, "\x00\x02\x00\x04", 4), 0);
    Psx_CdIntToPos(17814 + 150, position);
    Expect("the position of a sector", memcmp(position, "\x04\x01\x39\x04", 4), 0);
    for (i = 0; i < 400000; i++) {
        Psx_CdIntToPos(i, position);
        if (Psx_CdPosToInt(position) != i) {
            Expect("a sector from its position", Psx_CdPosToInt(position), i);
            break;
        }
    }

    /* The commands. */
    memset(answer, 0xAA, sizeof(answer));
    Expect("the result of the command 1", Psx_DsControl(1, NULL, answer), 1);
    Expect("the answer", memcmp(answer, "\x02\0\0\0\0\0\0\0", 8), 0);
    Expect("the number of tracks", Psx_DsGetToc(toc), 1);
    /* 200 sectors and the gap are 4 seconds and 50 sectors. */
    Expect("the end of the disc", toc[0] * 1000 + toc[1], 4);
    Expect("the start of track 1", toc[4] * 1000 + toc[5], 2);
    Expect("the state of LIBDS", Psx_DsSystemStatus(), 1);
    Expect("the result of CdSync", Psx_CdSync(0, NULL), 2);

    /* The files. */
    ExpectFile("\\A.DAT;1", 30, 5000, "A.DAT;1");
    ExpectFile("\\ONE\\B.DAT;1", 50, 100 * SECTOR, "B.DAT;1");
    ExpectFile("\\ONE\\TWO\\C.DAT;1", 60, 10, "C.DAT;1");
    ExpectFile("\\LONGNAME.DATxx", 40, 1, "LONGNAME.DAT;1"); /* 12 characters count */
    ExpectFile("\\TWO\\C.DAT;1", 0, 0, NULL);                /* TWO is not in the root */
    ExpectFile("\\NONE.DAT;1", 0, 0, NULL);
    ExpectFile("\\ONE\\", 0, 0, NULL);
    ExpectFile("A.DAT;1", 0, 0, NULL);

    /* A read: 150 sectors in one second, so 5 sectors in 2 vertical blanks. */
    Expect("a wait with no read", Psx_CdReadSync(0, NULL), 0);
    Expect("the result of the mode", Psx_CdControlB(0xE, mode, NULL), 1);
    Seek(50);
    start = Clock_StepCount();
    memset(sBuffer, 0, sizeof(sBuffer));
    Expect("the result of CdRead", Psx_CdRead(5, sBuffer, 0x80), 1);
    Expect("the sectors before a frame", Psx_CdReadSync(1, NULL), 5);
    Psx_DsControl(1, NULL, answer);
    Expect("the status in a read", answer[0], 0x22);
    Clock_Step();
    Expect("the sectors after one frame", Psx_CdReadSync(1, NULL), 3);
    Clock_Step();
    Expect("the sectors after two frames", Psx_CdReadSync(1, NULL), 0);
    ExpectData(50, 5);
    Expect("a byte after the read", sBuffer[5 * SECTOR], 0);
    Seek(90);
    start = Clock_StepCount();
    Psx_CdRead(75, sBuffer, 0x80);
    Expect("the result of the wait", Psx_CdReadSync(0, NULL), 0);
    Expect("the frames of 75 sectors", (int)(Clock_StepCount() - start), 30);
    ExpectData(90, 75);
    Seek(90);
    start = Clock_StepCount();
    Psx_CdRead(75, sBuffer, 0);
    Psx_CdReadSync(0, NULL);
    Expect("the frames at normal speed", (int)(Clock_StepCount() - start), 60);
    Expect("a read of no sectors", Psx_CdRead(0, sBuffer, 0x80), 0);

    /* The timeout of the library counts from the start of the last read. */
    start = Clock_StepCount();
    while (Clock_StepCount() - start < 1200) {
        Clock_Step();
    }
    Expect("the wait after 1200 frames", Psx_CdReadSync(1, NULL), 0);
    Clock_Step();
    Expect("the wait after 1201 frames", Psx_CdReadSync(1, NULL), -1);

    CheckOverlay();
    CheckSound();

    Expect("a file on a device that is not there", Psx_open("dev:FILE", 1), -1);
    Expect("a file with no device", Psx_open("FILE", 1), -1);

    if (sErrors == 0) {
        printf("The state of the CD functions is correct.\n");
    }
    return sErrors != 0;
}

/* ------------------------------------------------------------ stop */

static int CheckStop(const char *name, const char *path)
{
    MakeDisc(path);
    if (strcmp(name, "size") == 0 || strcmp(name, "header") == 0) {
        FILE *file = fopen(path, "r+b");

        if (file == NULL) {
            printf("ERROR: the test cannot open %s.\n", path);
            return 1;
        }
        fseek(file, strcmp(name, "size") == 0 ? 0 : 50 * RAW + 14, strcmp(name, "size") == 0 ? SEEK_END : SEEK_SET);
        fputc(0x99, file);
        fclose(file);
    } else if (strcmp(name, "tracks") == 0) {
        FILE *file = fopen(path, "w");

        fputs("FILE \"x.bin\" BINARY\n  TRACK 01 MODE2/2352\n  TRACK 02 AUDIO\n", file);
        fclose(file);
    }
    if (strcmp(name, "no-disc") != 0) {
        Disc_Open(path);
    }
    Psx_DsInit();
    if (strcmp(name, "no-disc") == 0) {
        Psx_DsControl(1, NULL, NULL);
    } else if (strcmp(name, "header") == 0) {
        Seek(50);
        Psx_CdRead(1, sBuffer, 0x80);
        Psx_CdReadSync(0, NULL);
    } else if (strcmp(name, "end") == 0) {
        Seek(DISC_SECTORS - 1);
        Psx_CdRead(2, sBuffer, 0x80);
        Psx_CdReadSync(0, NULL);
    } else if (strcmp(name, "in-read") == 0) {
        Seek(50);
        Psx_CdRead(2, sBuffer, 0x80);
        Psx_CdControl(9, NULL, NULL);
    } else if (strcmp(name, "interrupts-off") == 0) {
        Seek(50);
        Psx_CdRead(1, sBuffer, 0x80);
        Psx_EnterCriticalSection();
        Psx_CdReadSync(0, NULL);
    } else if (strcmp(name, "position") == 0) {
        Psx_DsControl(2, (const unsigned char *)"\xC8\0\0", NULL);
    } else if (strcmp(name, "command") == 0) {
        Psx_DsControl(0x06, NULL, NULL);
    } else if (strcmp(name, "stream") == 0) {
        Psx_DsControl(0x1B, NULL, NULL);
    } else if (strcmp(name, "packet") == 0) {
        Psx_DsPacket(0x80, (const unsigned char *)"\0\2\0", 0x06, NULL, 0);
    } else if (strcmp(name, "queue-off") == 0) {
        Psx_DsCommand(1, NULL, NULL, 0);
        Psx_EnterCriticalSection();
        Psx_DsControl(1, NULL, NULL);
    } else if (strcmp(name, "device") == 0) {
        Psx_open("bu00:FILE", 1);
    } else if (strncmp(name, "overlay-", 8) == 0) {
        int address = strcmp(name, "overlay-address") == 0;

        Overlay_Start();
        Seek(strcmp(name, "overlay-sector") == 0 ? 50 : strcmp(name, "overlay-part") == 0 ? DM_SECTOR : O1_SECTOR);
        Psx_CdRead(1, PS1_ADDR(Version_Get()->overlay_address + (address ? 4u : 0u)), 0x80);
        Psx_CdReadSync(0, NULL);
    }
    printf("ERROR: the program did not stop in the case %s.\n", name);
    return 1;
}

/* ------------------------------------------------------------ record */

static int ReadHex(const char *text, unsigned char *out, int limit)
{
    int count = 0;
    unsigned int value;

    while (count < limit && sscanf(text + count * 2, "%2x", &value) == 1) {
        out[count++] = (unsigned char)value;
    }
    return count;
}

static unsigned int Checksum(const unsigned char *data, int count)
{
    unsigned int hash = 0x811C9DC5u;
    int i;

    for (i = 0; i < count; i++) {
        hash = (hash ^ data[i]) * 0x1000193u;
    }
    return hash;
}

static void ExpectBytes(const char *line, const unsigned char *is, const char *expected, int limit)
{
    unsigned char bytes[64];
    int count = ReadHex(expected, bytes, limit);

    if (count == 0 || memcmp(is, bytes, (size_t)count) != 0) {
        printf("ERROR: the bytes are not those of the record: %s", line);
        sErrors++;
    }
}

static int CheckRecord(const char *path, const char *disc)
{
    static char line[4096];
    FILE *file = fopen(path, "r");
    int calls = 0, reads = 0, skipped = 0, sectors = 0;

    if (file == NULL) {
        printf("ERROR: the program cannot open %s.\n", path);
        return 1;
    }
    Disc_Open(disc);
    Psx_DsInit();
    while (fgets(line, sizeof(line), file) != NULL) {
        char call[32], a[256] = "", b[256] = "", c[256] = "", d[256] = "";
        unsigned char param[4] = { 0 }, answer[8] = { 0 };
        int fields = sscanf(line, "%*d %*d %31s %255s %255s %255s %255s", call, a, b, c, d);
        int before = sErrors;

        calls++;
        if (fields < 2) {
            printf("ERROR: the record is not correct: %s", line);
            sErrors++;
        } else if (strncmp(call + 2, "Control", 7) == 0) {
            int command = (int)strtol(a, NULL, 16);
            const unsigned char *given = ReadHex(b, param, 4) == 4 ? param : NULL;

            Expect(call, (strcmp(call, "DsControl") == 0    ? Psx_DsControl
                          : strcmp(call, "DsControlB") == 0 ? Psx_DsControlB
                          : strcmp(call, "CdControl") == 0  ? Psx_CdControl
                                                            : Psx_CdControlB)(command, given, answer), atoi(c));
            if (d[0] != '-') {
                unsigned char expected[8] = { 0 };

                /* Bit 0x20 is set while the drive of the PS1 comes to the end of a
                   read. That takes time there, and none here. */
                ReadHex(d, expected, 8);
                expected[0] &= (unsigned char)~0x20;
                Expect("the answer of the command", memcmp(answer, expected, 8), 0);
            }
        } else if (strcmp(call, "DsSystemStatus") == 0) {
            Expect(call, Psx_DsSystemStatus(), atoi(a));
        } else if (strcmp(call, "DsGetToc") == 0) {
            unsigned char toc[8] = { 0 };

            Expect(call, Psx_DsGetToc(toc), atoi(a));
            ExpectBytes(line, toc, b, 8);
        } else if (strcmp(call, "CdSync") == 0) {
            Expect(call, Psx_CdSync(0, NULL), atoi(b));
        } else if (strcmp(call, "CdIntToPos") == 0) {
            Psx_CdIntToPos((int)strtol(a, NULL, 16), param);
            ExpectBytes(line, param, b, 3);
        } else if (strcmp(call, "CdPosToInt") == 0) {
            ReadHex(a, param, 4);
            Expect(call, Psx_CdPosToInt(param), atoi(b));
        } else if (strcmp(call, "CdSearchFile") == 0) {
            File found;

            memset(&found, 0, sizeof(found));
            Expect(call, Psx_CdSearchFile(&found, a) != 0, atoi(b) != 0);
            /* The bytes after the name have no fixed value on the PS1. */
            ExpectBytes(line, (unsigned char *)&found, c, 8 + (int)strlen(found.name) + 1);
        } else if (strcmp(call, "CdRead") == 0) {
            sectors = (int)strtol(a, NULL, 16);
            if (sectors > (int)(sizeof(sBuffer) / SECTOR)) {
                sectors = 0;
                printf("ERROR: a read in the record is too large: %s", line);
                sErrors++;
                continue;
            }
            memset(sBuffer, 0, sizeof(sBuffer));
            Expect(call, Psx_CdRead(sectors, sBuffer, (int)strtol(c, NULL, 16)), atoi(d));
        } else if (strcmp(call, "CdReadSync") == 0) {
            Expect(call, Psx_CdReadSync((int)strtol(a, NULL, 16), NULL), atoi(b));
            if (c[0] != '\0') {
                Expect("the checksum of the read", (int)Checksum(sBuffer, sectors * SECTOR),
                       (int)strtoul(c, NULL, 16));
                reads++;
            }
        } else if (strcmp(call, "open") == 0) {
            Expect(call, Psx_open(a, 1), atoi(c));
        } else if (strcmp(call, "CdRead2") == 0) { /* the movies: not ready */
            skipped++;
        } else {
            printf("ERROR: the record has the function %s.\n", call);
            sErrors++;
        }
        if (sErrors != before) {
            printf("    in the line: %s", line);
        }
    }
    fclose(file);
    printf("files: %d calls, %d reads, %d calls left out (streams), %d errors.\n", calls, reads, skipped, sErrors);
    return reads == 0 || sErrors != 0;
}

/* ------------------------------------------------------------ disc */

static int CheckDisc(const char *path, const char *disc)
{
    char line[512], name[256], expected[64], is[64];
    FILE *list = fopen(path, "r");
    int files = 0, found = 0, sector;
    unsigned int size, bytes = 0;

    if (list == NULL) {
        printf("ERROR: the program cannot open %s.\n", path);
        return 1;
    }
    Disc_Open(disc);
    Psx_DsInit();
    while (fgets(line, sizeof(line), list) != NULL) {
        Sha1 sha;
        File file;
        char full[300] = "\\";
        size_t i;

        if (sscanf(line, "%d %u %255s %63s", &sector, &size, name, expected) != 4 || line[0] == '#') {
            continue;
        }
        files++;
        bytes += size;
        strcat(strcat(full, name), ";1");
        for (i = 0; full[i] != '\0'; i++) {
            full[i] = (char)(full[i] == '/' ? '\\' : full[i]);
        }
        /* CdSearchFile reads 64 entries of a folder, so it does not find each file. */
        if (Psx_CdSearchFile(&file, full)) {
            found++;
            Expect(full, Psx_CdPosToInt(file.position), sector);
            Expect(full, (int)file.size, (int)size);
        }
        Seek(sector);
        Sha1Start(&sha);
        while (size > 0) {
            int count = (int)((size + SECTOR - 1) / SECTOR);
            unsigned int part;

            count = count < CHUNK ? count : CHUNK;
            part = size < (unsigned int)count * SECTOR ? size : (unsigned int)count * SECTOR;
            Seek(sector);
            Psx_CdRead(count, sBuffer, 0x80);
            Expect("the result of the read", Psx_CdReadSync(0, NULL), 0);
            Sha1Add(&sha, sBuffer, part);
            sector += count;
            size -= part;
        }
        Sha1End(&sha, is);
        if (strcmp(is, expected) != 0) {
            printf("ERROR: the SHA-1 of %s is %s. It must be %s.\n", name, is, expected);
            sErrors++;
        }
    }
    fclose(list);
    printf("files: %d files, %u bytes, %d found by name, %d errors.\n", files, bytes, found, sErrors);
    return files == 0 || sErrors != 0;
}

int main(int argc, char **argv)
{
    TakeDisc(&argc, &argv);
    if (argc == 3 && strcmp(argv[1], "state") == 0) {
        return CheckState(argv[2]);
    }
    if (argc == 4 && strcmp(argv[1], "stop") == 0) {
        return CheckStop(argv[2], argv[3]);
    }
    if (argc == 4 && strcmp(argv[1], "record") == 0) {
        return CheckRecord(argv[2], argv[3]);
    }
    if (argc == 4 && strcmp(argv[1], "disc") == 0) {
        return CheckDisc(argv[2], argv[3]);
    }
    fputs("Use one of these commands:\n"
          "    files-test us|jp state FILE\n"
          "    files-test us|jp stop CASE FILE\n"
          "    files-test us|jp record RECORD DISC\n"
          "    files-test us|jp disc LIST DISC\n", stderr);
    return 2;
}
