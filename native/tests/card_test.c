/*
 * The test of the memory card part: card_file.c, card_bios.c and libmcrd.c.
 *
 *   card-test state PREFIX         Check the functions with invented files. PREFIX is the
 *                                  start of the names of the files that the test can write.
 *   card-test busy PREFIX          Save while another program has the file open (Windows).
 *   card-test saves PREFIX         Check the folder with one file for each save.
 *   card-test stop CASE PREFIX     Do something that must stop the program.
 *   card-test record CASE RECORD FOLDER PREFIX
 *                                  Do the calls of a record from the emulator
 *                                  (tools/native/card_record.lua). Compare each result, the
 *                                  state in each vertical blank, and the cards at the end:
 *                                  FOLDER has the cards of the emulator. CASE tells the
 *                                  cards at the start: a or b (card-calls-a.txt and
 *                                  card-calls-b.txt), or the file of a card for slot 1.
 *   card-test game CASE RECORD FOLDER PREFIX
 *                                  The same for a record of the calls of the game. The loads
 *                                  of the game change which slot is the next one, and this
 *                                  test does not know that. So it compares the length of
 *                                  each command, and one vertical blank more or less is
 *                                  good.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/stat.h>
#endif

#include "card_bios.h"
#include "card_file.h"
#include "frame_clock.h"
#include "interrupts.h"
#include "libmcrd.h"
#include "platform.h"
#include "test_disc.h"

void Psx_MemCardInit(int shared);
void Psx_MemCardStart(void);
void Psx__bu_init(void);
int Psx_MemCardExist(int channel);
int Psx_MemCardAccept(int channel);
int Psx_MemCardReadFile(int channel, const char *name, u8 *data, int offset, int size);
int Psx_MemCardWriteFile(int channel, const char *name, u8 *data, int offset, int size);
int Psx_MemCardSync(int mode, int *command, int *result);
int Psx_MemCardCreateFile(int channel, const char *name, int blocks);
int Psx_MemCardDeleteFile(int channel, const char *name);
int Psx_MemCardFormat(int channel);
int Psx_MemCardGetDirentry(int channel, const char *pattern, u8 *entries, int *count, int first, int most);
int Psx_ResetCallback(void);
int Psx_EnterCriticalSection(void);

#define MOST_ERRORS 20
#define MOST_LINE 40000
#define MOST_PATH 1000
#define MOST_DATA 0x4000
#define ENTRY_SIZE 0x28
#define TEST_SECTOR 63 /* card_bios.c does not write it */

static int sErrors;
static char sPaths[CARD_SLOTS][MOST_PATH];
static u8 sData[MOST_DATA], sEntries[15 * ENTRY_SIZE];

static void Expect(const char *name, int is, int expected)
{
    if (is != expected && sErrors++ < MOST_ERRORS) {
        printf("ERROR: %s is 0x%X. It must be 0x%X.\n", name, (unsigned int)is, (unsigned int)expected);
    }
}

/* ------------------------------------------------------------------------- files */

static void SetPaths(const char *prefix)
{
    int i;

    for (i = 0; i < CARD_SLOTS; i++) {
        snprintf(sPaths[i], sizeof(sPaths[i]), "%s-%d.tmp", prefix, i + 1);
        remove(sPaths[i]);
    }
}

static void WriteData(const char *path, const u8 *data, size_t size)
{
    FILE *file = fopen(path, "wb");

    if (file == NULL || fwrite(data, 1, size, file) != size || fclose(file) != 0) {
        printf("ERROR: the test cannot write %s.\n", path);
        exit(1);
    }
}

/* The result is null if there is no such file with the size of a card. */
static const u8 *ReadData(const char *path)
{
    static u8 data[CARD_SIZE + 1];
    FILE *file = fopen(path, "rb");
    size_t size = 0;

    if (file != NULL) {
        size = fread(data, 1, sizeof(data), file);
        fclose(file);
    }
    return size == CARD_SIZE ? data : NULL;
}

static void Start(void)
{
    Psx_ResetCallback();
    Psx_MemCardInit(1);
    Psx_MemCardStart();
}

static int Wait(void)
{
    int command, result = -1;

    Psx_MemCardSync(0, &command, &result);
    return result;
}

static void Fill(int first, int size)
{
    int i;

    for (i = 0; i < size; i++) {
        sData[i] = (u8)(i * 7 + (i >> 7) * 13 + first);
    }
}

static int IsFilled(int first, int size)
{
    int i;

    for (i = 0; i < size; i++) {
        if (sData[i] != (u8)(i * 7 + (i >> 7) * 13 + first)) {
            return 0;
        }
    }
    return 1;
}

/* ------------------------------------------------------------------------- state */

static int HasOldState(const u8 *old)
{
    const u8 *now = ReadData(sPaths[0]);

    return now != NULL && memcmp(now, old, CARD_SIZE) == 0;
}

static void CheckState(void)
{
    static u8 old[CARD_SIZE];
    char temporary[MOST_PATH + 40];
    int count = -1, i;
    FILE *file;

    /* A file of a run that stopped in a write. It has no effect. */
    snprintf(temporary, sizeof(temporary), "%s.dragon-seeds-tmp", sPaths[0]);
    WriteData(temporary, (const u8 *)"half", 4);

    CardFile_Insert(0, sPaths[0]);
    CardFile_MakeEmpty(old);
    Expect("the new file", HasOldState(old), 1);
    Start();
    Expect("MemCardSync with no command", Psx_MemCardSync(1, NULL, NULL), -1);
    Expect("a card that is new", (Psx_MemCardAccept(0), Wait()), 3);
    Expect("MemCardExist", (Psx_MemCardExist(0), Wait()), 0);
    Expect("the empty slot", (Psx_MemCardExist(0x10), Wait()), 1);
    Expect("the file after the reads", HasOldState(old), 1);

    Expect("MemCardCreateFile", Psx_MemCardCreateFile(0, "TEST", 2), 0);
    Expect("the file after the create", HasOldState(old), 0);
    memcpy(old, ReadData(sPaths[0]), CARD_SIZE);
    Fill(5, 0x4000);
    Expect("MemCardWriteFile", Psx_MemCardWriteFile(0, "TEST", sData, 0, 0x4000), 1);
    Expect("a command during a command", Psx_MemCardExist(0), 0);
    Expect("MemCardFormat during a command", Psx_MemCardFormat(0), -1);
    for (i = 0; i < 100; i++) {
        Clock_Step();
        Expect("the file during a write", HasOldState(old), 1);
    }
    Expect("the end of the write", Wait(), 0);
    Expect("the file after the write", HasOldState(old), 0);
    file = fopen(temporary, "rb");
    Expect("the second file at the end", file != NULL, 0);

    memset(sData, 0, sizeof(sData));
    Expect("MemCardReadFile", Psx_MemCardReadFile(0, "TEST", sData, 0, 0x4000), 1);
    Expect("the end of the read", Wait(), 0);
    Expect("the data", IsFilled(5, 0x4000), 1);
    Expect("a file that is there", Psx_MemCardCreateFile(0, "TEST", 1), 6);
    Expect("a card that is full", Psx_MemCardCreateFile(0, "LARGE", 14), 7);
    Expect("MemCardGetDirentry", Psx_MemCardGetDirentry(0, "*", sEntries, &count, 0, 15), 0);
    Expect("the number of files", count, 1);
    Expect("the name", memcmp(sEntries, "TEST", 5), 0);
    Expect("the size", sEntries[0x18] | sEntries[0x19] << 8, 0x4000);
    Expect("MemCardDeleteFile", Psx_MemCardDeleteFile(0, "TEST"), 0);
    Expect("a file that is not there", Psx_MemCardDeleteFile(0, "TEST"), 5);
    Expect("MemCardFormat", Psx_MemCardFormat(0), 0);
    /* The format writes the directory, and the data of the old files stays. */
    CardFile_MakeEmpty(old);
    Expect("the file after the format", memcmp(ReadData(sPaths[0]), old, 36 * CARD_SECTOR_SIZE), 0);
}

/* The player removes the card, also in the middle of a command, and puts it back. */
static void CheckRemoval(void)
{
    static u8 before[CARD_SIZE];
    const u8 *card;
    int i, changed = 0;

    Expect("a file for the removal", Psx_MemCardCreateFile(0, "TEST", 1), 0);
    Fill(5, 0x2000);
    Expect("a write", (Psx_MemCardWriteFile(0, "TEST", sData, 0, 0x2000), Wait()), 0);
    memcpy(before, ReadData(sPaths[0]), CARD_SIZE);

    CardBios_SetOut(0, 1);
    Expect("MemCardExist with no card", (Psx_MemCardExist(0), Wait()), 1);
    Expect("MemCardAccept with no card", (Psx_MemCardAccept(0), Wait()), 1);
    Expect("MemCardCreateFile with no card", Psx_MemCardCreateFile(0, "OTHER", 1), 1);
    Expect("the file with no card", HasOldState(before), 1);
    CardBios_SetOut(0, 0);
    Expect("MemCardExist after the card came back", (Psx_MemCardExist(0), Wait()), 3);
    Expect("MemCardAccept after the card came back", (Psx_MemCardAccept(0), Wait()), 3);
    Expect("MemCardExist after the accept", (Psx_MemCardExist(0), Wait()), 0);

    Fill(9, 0x2000);
    Expect("a write that the removal stops", Psx_MemCardWriteFile(0, "TEST", sData, 0, 0x2000), 1);
    for (i = 0; i < 40; i++) {
        Clock_Step();
    }
    CardBios_SetOut(0, 1);
    Expect("the result of that write", Wait(), 1);
    /* As on a real card: the sectors before the removal are new, and the others are old. */
    card = ReadData(sPaths[0]);
    for (i = 0; i < CARD_SECTORS; i++) {
        if (memcmp(card + i * CARD_SECTOR_SIZE, before + i * CARD_SECTOR_SIZE, CARD_SECTOR_SIZE) != 0) {
            Expect("the place of a changed sector", i, 0x2000 / CARD_SECTOR_SIZE + changed++);
        }
    }
    Expect("some sectors changed, and not all", changed > 0 && changed < 0x2000 / CARD_SECTOR_SIZE, 1);
    CardBios_SetOut(0, 0);
    Expect("MemCardAccept after the write", (Psx_MemCardAccept(0), Wait()), 3);
    Expect("the write again", (Psx_MemCardWriteFile(0, "TEST", sData, 0, 0x2000), Wait()), 0);
    memset(sData, 0, sizeof(sData));
    Expect("the read", (Psx_MemCardReadFile(0, "TEST", sData, 0, 0x2000), Wait()), 0);
    Expect("the data after the second write", IsFilled(9, 0x2000), 1);

    Expect("a read that the removal stops", Psx_MemCardReadFile(0, "TEST", sData, 0, 0x2000), 1);
    for (i = 0; i < 40; i++) {
        Clock_Step();
    }
    CardBios_SetOut(0, 1);
    Expect("the result of that read", Wait(), 1);
    CardBios_SetOut(0, 0);
}

/* ------------------------------------------------------------------------- saves */

static char sFolder[MOST_PATH];

static void MakeTestFolder(const char *folder)
{
#ifdef _WIN32
    CreateDirectoryA(folder, NULL);
#else
    mkdir(folder, 0777);
#endif
}

static const char *InFolder(const char *name)
{
    static char path[MOST_PATH + 60];

    snprintf(path, sizeof(path), "%s/%s", sFolder, name);
    return path;
}

/* An empty folder: remove the files of the last run. */
static void SetFolder(const char *prefix)
{
    static const char *const names[] = { "A.sav", "B.sav", "TEST.sav", "NEW.sav", "bad name.sav", "notes.txt" };
    char name[20];
    size_t i;

    snprintf(sFolder, sizeof(sFolder), "%s-saves", prefix);
    MakeTestFolder(sFolder);
    for (i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
        remove(InFolder(names[i]));
    }
    for (i = 0; i < 16; i++) {
        snprintf(name, sizeof(name), "S%02d.sav", (int)i);
        remove(InFolder(name));
    }
}

/* The size of a file, or -1. Its first bytes go to sData. */
static int ReadSaveFile(const char *name)
{
    FILE *file = fopen(InFolder(name), "rb");
    int size;

    if (file == NULL) {
        return -1;
    }
    memset(sData, 0, sizeof(sData));
    size = (int)fread(sData, 1, sizeof(sData), file);
    fclose(file);
    return size;
}

static void CheckSaves(void)
{
    static u8 before[MOST_DATA];
    int count = -1;

    Fill(1, 0x4000);
    WriteData(InFolder("B.sav"), sData, 0x4000);
    Fill(2, 0x2000);
    WriteData(InFolder("A.sav"), sData, 0x2000);
    WriteData(InFolder("notes.txt"), (const u8 *)"note", 4);
    CardFile_InsertFolder(0, sFolder);
    Start();
    Expect("the card of the folder", (Psx_MemCardAccept(0), Wait()), 3);
    Expect("MemCardGetDirentry", Psx_MemCardGetDirentry(0, "*", sEntries, &count, 0, 15), 0);
    Expect("the number of saves", count, 2);
    Expect("the first name", memcmp(sEntries, "A", 2), 0);
    Expect("the second name", memcmp(sEntries + ENTRY_SIZE, "B", 2), 0);
    Expect("the size of the second save", sEntries[ENTRY_SIZE + 0x18] | sEntries[ENTRY_SIZE + 0x19] << 8, 0x4000);
    memset(sData, 0, sizeof(sData));
    Expect("the read of two blocks", (Psx_MemCardReadFile(0, "B", sData, 0, 0x4000), Wait()), 0);
    Expect("the data of two blocks", IsFilled(1, 0x4000), 1);

    /* A new save, and a write in the second half of an old one. */
    Expect("MemCardCreateFile", Psx_MemCardCreateFile(0, "NEW", 1), 0);
    Expect("the size of the new file", ReadSaveFile("NEW.sav"), 0x2000);
    Fill(3, 0x2000);
    Expect("the write of the new save", (Psx_MemCardWriteFile(0, "NEW", sData, 0, 0x2000), Wait()), 0);
    Expect("the new file", ReadSaveFile("NEW.sav") == 0x2000 && IsFilled(3, 0x2000), 1);
    ReadSaveFile("A.sav");
    memcpy(before, sData, 0x2000);
    Fill(4, 0x1000);
    memcpy(before + 0x1000, sData, 0x1000);
    Expect("the write at 0x1000", (Psx_MemCardWriteFile(0, "A", sData, 0x1000, 0x1000), Wait()), 0);
    Expect("the file after the write", ReadSaveFile("A.sav") == 0x2000 && memcmp(sData, before, 0x2000) == 0, 1);
    Expect("the other file", ReadSaveFile("B.sav") == 0x4000 && IsFilled(1, 0x4000), 1);
    Expect("no second file", ReadSaveFile("A.sav.dragon-seeds-tmp"), -1);

    /* A delete removes one file, and only that one. */
    Expect("MemCardDeleteFile", Psx_MemCardDeleteFile(0, "B"), 0);
    Expect("the deleted file", ReadSaveFile("B.sav"), -1);
    Expect("the file that stays", ReadSaveFile("A.sav"), 0x2000);
    Expect("the file that is not a save", ReadSaveFile("notes.txt"), 4);

    /* The next start of the program reads the same saves. */
    CardFile_InsertFolder(1, sFolder);
    Start();
    Expect("the card of the second start", (Psx_MemCardAccept(0x10), Wait()), 3);
    Expect("MemCardGetDirentry again", Psx_MemCardGetDirentry(0x10, "*", sEntries, &count, 0, 15), 0);
    Expect("the number of saves again", count, 2);
    memset(sData, 0, sizeof(sData));
    Expect("the read again", (Psx_MemCardReadFile(0x10, "NEW", sData, 0, 0x2000), Wait()), 0);
    Expect("the data again", IsFilled(3, 0x2000), 1);
}

/* -------------------------------------------------------------------------- busy */

#ifdef _WIN32
static HANDLE sOther;
static int sAsks;

/* Another program opens the card file, and does not let this one replace it. */
static void OpenAsOther(void)
{
    sOther = CreateFileA(sPaths[0], GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    Expect("the file of the other program", sOther != INVALID_HANDLE_VALUE, 1);
}

static DWORD WINAPI CloseSoon(void *unused)
{
    (void)unused;
    Sleep(300);
    CloseHandle(sOther);
    return 0;
}

static int CloseAndTryAgain(const char *message)
{
    sAsks++;
    Expect("the name in the question", strstr(message, "card-busy") != NULL, 1);
    if (sAsks == 2) {
        CloseHandle(sOther);
    }
    return 1;
}

static void CheckBusy(void)
{
    static u8 old[CARD_SIZE];
    char temporary[MOST_PATH + 40];
    HANDLE thread;

    snprintf(temporary, sizeof(temporary), "%s.dragon-seeds-tmp", sPaths[0]);
    CardFile_Insert(0, sPaths[0]);
    Start();
    Platform_SetAskFunction(CloseAndTryAgain);

    /* A short time: the program does not ask. */
    CardFile_MakeEmpty(old);
    OpenAsOther();
    thread = CreateThread(NULL, 0, CloseSoon, NULL, 0, NULL);
    Expect("a save while the file is busy", Psx_MemCardCreateFile(0, "ONE", 1), 0);
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    Expect("the questions after a short time", sAsks, 0);
    Expect("the file after a short time", HasOldState(old), 0);

    /* A long time: the player tries again two times. */
    memcpy(old, ReadData(sPaths[0]), CARD_SIZE);
    OpenAsOther();
    Expect("a save while the file is busy for a long time", Psx_MemCardCreateFile(0, "TWO", 1), 0);
    Expect("the questions after a long time", sAsks, 2);
    Expect("the file after a long time", HasOldState(old), 0);
    Expect("the second file at the end", GetFileAttributesA(temporary) == INVALID_FILE_ATTRIBUTES, 1);
}
#endif

/* -------------------------------------------------------------------------- stop */

static int Stop(const char *name)
{
    static u8 image[CARD_SIZE + 1];

    CardFile_MakeEmpty(image);
    if (strcmp(name, "size") == 0) {
        WriteData(sPaths[0], image, CARD_SIZE + 1);
        CardFile_Insert(0, sPaths[0]);
    } else if (strcmp(name, "kind") == 0) {
        image[0] = 'P';
        WriteData(sPaths[0], image, CARD_SIZE);
        CardFile_Insert(0, sPaths[0]);
    } else if (strcmp(name, "same") == 0) {
        char again[MOST_PATH + 2];

        snprintf(again, sizeof(again), "./%s", sPaths[0]);
        CardFile_Insert(0, sPaths[0]);
        CardFile_Insert(1, again);
    } else if (strcmp(name, "folder") == 0) {
        CardFile_Insert(0, "a folder that is not there/card.mcd");
    } else if (strncmp(name, "save-", 5) == 0) {
        int i;

        if (strcmp(name, "save-size") == 0) {
            WriteData(InFolder("A.sav"), image, 0x2001);
        } else if (strcmp(name, "save-name") == 0) {
            WriteData(InFolder("bad name.sav"), image, 0x2000);
        } else if (strcmp(name, "save-count") == 0) {
            for (i = 0; i < 16; i++) {
                char file[20];

                snprintf(file, sizeof(file), "S%02d.sav", i);
                WriteData(InFolder(file), image, 0x2000);
            }
        } else if (strcmp(name, "save-space") == 0) {
            WriteData(InFolder("A.sav"), image, 0x2000 * 8);
            WriteData(InFolder("B.sav"), image, 0x2000 * 8);
        }
        CardFile_InsertFolder(0, sFolder);
        Start();
        /* Another program makes a file with the name of the new save. */
        WriteData(InFolder("TEST.sav"), image, 0x2000);
        Psx_MemCardCreateFile(0, "TEST", 1);
    } else if (strcmp(name, "place") == 0) {
        /* A folder with the name of the second file: the program cannot make that file. */
        char temporary[MOST_PATH + 40];

        snprintf(temporary, sizeof(temporary), "%s.dragon-seeds-tmp", sPaths[0]);
#ifdef _WIN32
        CreateDirectoryA(temporary, NULL);
#else
        mkdir(temporary, 0777);
#endif
        CardFile_Insert(0, sPaths[0]);
    } else if (strcmp(name, "damaged") == 0) {
        u8 *entry = image + CARD_SECTOR_SIZE;

        entry[0] = 0x51;
        entry[5] = 0x40;
        entry[8] = 200;
        entry[9] = 0;
        entry[10] = 'A';
        entry[CARD_SECTOR_SIZE - 1] = CardFile_Checksum(entry);
        WriteData(sPaths[0], image, CARD_SIZE);
        CardFile_Insert(0, sPaths[0]);
        Start();
    } else {
        CardFile_Insert(0, sPaths[0]);
        Start();
        if (strcmp(name, "changed") == 0) {
            image[CARD_SIZE - 1] = 1;
            WriteData(sPaths[0], image, CARD_SIZE);
            Psx_MemCardCreateFile(0, "TEST", 1);
        } else if (strcmp(name, "removed") == 0) {
            remove(sPaths[0]);
            Psx_MemCardCreateFile(0, "TEST", 1);
#ifdef _WIN32
        } else if (strcmp(name, "busy") == 0) {
            OpenAsOther();
            Psx_MemCardCreateFile(0, "TEST", 1);
#endif
        } else if (strcmp(name, "channel") == 0) {
            Psx_MemCardExist(1);
        } else if (strcmp(name, "end") == 0) {
            Psx_MemCardCreateFile(0, "TEST", 1);
            Psx_MemCardReadFile(0, "TEST", sData, 0x1F80, 0x100);
            Wait();
        } else if (strcmp(name, "cut") == 0) {
            Psx_MemCardReadFile(0, "TEST", (u8 *)(uintptr_t)0x12345678, 0, 0x80);
        } else if (strcmp(name, "blocks") == 0) {
            Psx_MemCardCreateFile(0, "TEST", 0);
        } else if (strcmp(name, "interrupts-off") == 0) {
            Psx_MemCardExist(0);
            Psx_EnterCriticalSection();
            Wait();
        }
    }
    return 1;
}

/* ------------------------------------------------------------------------ record */

static FILE *sRecord;
static char sLine[MOST_LINE];
static int sLineNumber, sBlanks;

static int NextLine(void)
{
    if (fgets(sLine, sizeof(sLine), sRecord) == NULL) {
        return 0;
    }
    sLine[strcspn(sLine, "\r\n")] = '\0';
    sLineNumber++;
    return 1;
}

static void Compare(const char *name, const char *is)
{
    if (strcmp(is, sLine) != 0 && sErrors++ < MOST_ERRORS) {
        printf("ERROR: line %d: %s is\n  %.200s\nIt must be\n  %.200s\n", sLineNumber, name, is, sLine);
    }
}

static InterruptHandler sVBlankHandler;
static int sIsInCall, sIsGame;

/* One vertical blank. In a call, the next line of the record must be the state after it. */
static void OnVBlank(void)
{
    char is[100];
    int command, result, isDone;

    sVBlankHandler();
    sBlanks++;
    if (sIsGame) {
        return;
    }
    if (sIsInCall && !NextLine()) {
        strcpy(sLine, "the end of the record");
    }
    Card_GetState(&command, &result, &isDone);
    snprintf(is, sizeof(is), "blank %x %x %x", (unsigned int)command, (unsigned int)result, (unsigned int)isDone);
    Compare("the state", is);
    if (sErrors >= MOST_ERRORS) {
        exit(1); /* a call can wait without end then */
    }
}

static int Hex(const char *text)
{
    return (int)strtoul(text, NULL, 16);
}

static char *PutHex(char *text, const u8 *data, int size)
{
    while (size-- > 0) {
        text += sprintf(text, "%02x", *data++);
    }
    return text;
}

static unsigned int Number(const u8 *place)
{
    return place[0] | (unsigned int)place[1] << 8 | (unsigned int)place[2] << 16 | (unsigned int)place[3] << 24;
}

/* The bytes of a name after its end have no meaning in the emulator. Make them 0. */
static void CleanNames(void)
{
    char *word = strchr(sLine + 2, ' ');

    while (word != NULL && (word = strchr(word + 1, ' ')) != NULL) {
        int i, hasEnded = 0;

        if (strlen(word) < 1 + 28 * 2 || word[1 + 28 * 2] != ' ') {
            continue; /* the number of a sector */
        }
        for (i = 0; i < 20; i++) {
            hasEnded |= memcmp(word + 1 + i * 2, "00", 2) == 0;
            if (hasEnded) {
                memcpy(word + 1 + i * 2, "00", 2);
            }
        }
    }
}

/* The number of vertical blanks of a command of the game, here and in the record. */
static void CompareLength(const char *name, int is, int expected)
{
    if (abs(is - expected) > 1 && sErrors++ < MOST_ERRORS) {
        printf("ERROR: line %d: %s needs %d vertical blanks. It must need %d.\n", sLineNumber, name, is, expected);
    }
}

/* The next line that is not a vertical blank. The result is the number of the blanks. */
static int SkipBlanks(void)
{
    int blanks = 0;

    while (NextLine() && strncmp(sLine, "blank ", 6) == 0) {
        blanks++;
    }
    return blanks;
}

static int CompareCard(int slot, const char *folder)
{
    static u8 is[CARD_SIZE];
    char path[MOST_PATH];
    const u8 *file = ReadData(sPaths[slot]), *expected;
    int sector, differences = 0;

    if (file == NULL) {
        printf("ERROR: there is no card %s.\n", sPaths[slot]);
        return 1;
    }
    memcpy(is, file, CARD_SIZE);
    snprintf(path, sizeof(path), "%s/memcard%d.mcd", folder, slot + 1);
    expected = ReadData(path);
    if (expected == NULL) {
        printf("ERROR: there is no card %s.\n", path);
        return 1;
    }
    for (sector = 0; sector < CARD_SECTORS; sector++) {
        if (sector != TEST_SECTOR &&
            memcmp(is + sector * CARD_SECTOR_SIZE, expected + sector * CARD_SECTOR_SIZE, CARD_SECTOR_SIZE) != 0) {
            printf("ERROR: the sector %d of the card in slot %d is different.\n", sector, slot + 1);
            differences++;
        }
    }
    return differences;
}

static int Record(const char *name, const char *path, const char *folder)
{
    static char is[MOST_LINE], call[MOST_LINE];
    static u8 blank[CARD_SIZE];
    int calls = 0, readSize = 0, cards = 0, slot;
    int length = 0, recordLength = -1; /* of the command of the game that is active, or -1 */
    int entryCount = 0; /* a call that does not set it leaves the old number, as in the emulator */

    if (strcmp(name, "b") == 0) {
        /* Slot 1 has a card with no format. */
        WriteData(sPaths[0], blank, CARD_SIZE);
        CardFile_Insert(1, sPaths[1]);
    } else if (strcmp(name, "a") != 0) {
        const u8 *card = ReadData(name);

        if (card == NULL) {
            printf("ERROR: the test cannot read the card %s.\n", name);
            return 1;
        }
        WriteData(sPaths[0], card, CARD_SIZE);
    }
    CardFile_Insert(0, sPaths[0]);
    sRecord = fopen(path, "rb");
    if (sRecord == NULL) {
        printf("ERROR: the test cannot read the record %s.\n", path);
        return 1;
    }
    Psx_ResetCallback();
    sVBlankHandler = Interrupt_SetHandler(INTERRUPT_VBLANK, OnVBlank);
    while (NextLine()) {
        char *words[5] = { "", "", "", "", "" }, *word, *end = is;
        int count = 0, channel, result = 0, a = 0, b = 0;

        if (strncmp(sLine, "blank ", 6) == 0) {
            if (!sIsGame) {
                Clock_Step();
            } else if (recordLength >= 0) {
                recordLength++;
                if (strcmp(sLine, "blank 0 0 1") == 0) {
                    CompareLength("a command", length, recordLength);
                    recordLength = -1;
                }
            }
            continue;
        }
        if (strncmp(sLine, "data ", 5) == 0) {
            strcpy(is, "data ");
            PutHex(is + 5, sData, readSize);
            Compare("the data", is);
            continue;
        }
        strcpy(call, sLine);
        for (word = strtok(call, " "); word != NULL && count < 5; word = strtok(NULL, " ")) {
            words[count++] = word;
        }
        channel = Hex(words[1]);
        if (sIsGame && strcmp(words[0], "sync") == 0) {
            SkipBlanks();
            if (strncmp(sLine, "= 1 ", 4) == 0) {
                Psx_MemCardSync(1, &a, &b);
                sprintf(is, "= 1 %x %x", (unsigned int)a, (unsigned int)b);
                Compare("sync", is);
            }
            continue;
        }
        sIsInCall = 1;
        length = sBlanks;
        if (strcmp(words[0], "init") == 0) {
            Psx_MemCardInit(1);
        } else if (strcmp(words[0], "start") == 0) {
            Psx_MemCardStart();
        } else if (strcmp(words[0], "bu") == 0) {
            Psx__bu_init();
        } else if (strcmp(words[0], "exist") == 0) {
            result = Psx_MemCardExist(channel);
        } else if (strcmp(words[0], "accept") == 0) {
            result = Psx_MemCardAccept(channel);
        } else if (strcmp(words[0], "format") == 0) {
            result = Psx_MemCardFormat(channel);
        } else if (strcmp(words[0], "create") == 0) {
            result = Psx_MemCardCreateFile(channel, words[2], Hex(words[3]));
        } else if (strcmp(words[0], "delete") == 0) {
            result = Psx_MemCardDeleteFile(channel, words[2]);
        } else if (strcmp(words[0], "read") == 0) {
            readSize = Hex(words[4]);
            if (readSize > MOST_DATA) {
                printf("ERROR: the read at line %d is too large.\n", sLineNumber);
                return 1;
            }
            memset(sData, 0xEE, sizeof(sData));
            result = Psx_MemCardReadFile(channel, words[2], sData, Hex(words[3]), readSize);
        } else if (strcmp(words[0], "write") == 0) {
            int size = (int)strlen(words[4]) / 2, i;

            for (i = 0; i < size; i++) {
                char digits[3] = { words[4][i * 2], words[4][i * 2 + 1], '\0' };

                sData[i] = (u8)Hex(digits);
            }
            result = Psx_MemCardWriteFile(channel, words[2], sData, Hex(words[3]), size);
        } else if (strcmp(words[0], "entries") == 0) {
            result = Psx_MemCardGetDirentry(channel, words[2], sEntries, &entryCount, Hex(words[3]),
                                            Hex(words[4]));
        } else if (strcmp(words[0], "sync") == 0) {
            result = Psx_MemCardSync(channel, &a, &b);
        } else {
            printf("ERROR: the record is not correct at line %d.\n", sLineNumber);
            return 1;
        }
        sIsInCall = 0;
        calls++;
        length = sBlanks - length;
        if (sIsGame) {
            int blanks = SkipBlanks();
            int command, isDone = 0;

            if (strcmp(words[0], "init") != 0) { /* the game has more work in the first blanks */
                CompareLength(words[0], length, blanks);
            }
            Card_GetState(&command, &a, &isDone);
            if (command != 0 && result == 1) {
                recordLength = 0;
                for (length = 0; !isDone; length++) {
                    Clock_Step();
                    Card_GetState(&command, &a, &isDone);
                }
            }
        } else if (!NextLine()) {
            printf("ERROR: the record has no result for its last call.\n");
            return 1;
        }
        /* The record has no result of the functions that give none. */
        end += sprintf(end, "= %x", (unsigned int)result);
        if (strcmp(words[0], "sync") == 0 && result != -1) {
            sprintf(end, " %x %x", (unsigned int)a, (unsigned int)b);
        } else if (strcmp(words[0], "entries") == 0 && result == 0) {
            int i;

            CleanNames();
            end += sprintf(end, " %x", (unsigned int)entryCount);
            for (i = 0; i < entryCount; i++) {
                *end++ = ' ';
                end = PutHex(end, sEntries + i * ENTRY_SIZE, 28);
                end += sprintf(end, " %x", Number(sEntries + i * ENTRY_SIZE + 0x20));
            }
        }
        Compare(words[0], is);
    }
    fclose(sRecord);
    for (slot = 0; slot < CARD_SLOTS; slot++) {
        if (CardFile_IsInserted(slot)) {
            sErrors += CompareCard(slot, folder);
            cards++;
        }
    }
    printf("%d vertical blanks, %d calls and %d cards, %d differences.\n", sBlanks, calls, cards, sErrors);
    if (sBlanks == 0 || calls == 0) {
        printf("ERROR: the record has no vertical blank or no call.\n");
        return 1;
    }
    return sErrors != 0;
}

int main(int argc, char **argv)
{
    TakeDisc(&argc, &argv);
    if (argc == 3 && strcmp(argv[1], "state") == 0) {
        SetPaths(argv[2]);
        CheckState();
        CheckRemoval();
        return sErrors != 0;
    }
#ifdef _WIN32
    if (argc == 3 && strcmp(argv[1], "busy") == 0) {
        SetPaths(argv[2]);
        CheckBusy();
        return sErrors != 0;
    }
#endif
    if (argc == 3 && strcmp(argv[1], "saves") == 0) {
        SetFolder(argv[2]);
        CheckSaves();
        return sErrors != 0;
    }
    if (argc == 4 && strcmp(argv[1], "stop") == 0) {
        SetPaths(argv[3]);
        SetFolder(argv[3]);
        return Stop(argv[2]);
    }
    if (argc == 6 && (strcmp(argv[1], "record") == 0 || strcmp(argv[1], "game") == 0)) {
        sIsGame = strcmp(argv[1], "game") == 0;
        SetPaths(argv[5]);
        return Record(argv[2], argv[3], argv[4]);
    }
    printf("Usage: card-test us|jp state|saves PREFIX | stop CASE PREFIX | record|game CASE RECORD FOLDER PREFIX\n");
    return 2;
}
