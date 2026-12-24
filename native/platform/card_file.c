/*
 * The memory card files of the player. card_file.h tells how the program keeps them safe.
 */
#ifndef _WIN32
#define _DEFAULT_SOURCE
#define _XOPEN_SOURCE 700
#endif
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <io.h>
#include <windows.h>
#else
#include <time.h>
#include <unistd.h>
#endif

#include "card_file.h"
#include "platform.h"

/* The name of the second file. It has the name of this program, so that it is never a file
   of the player. */
#define TEMPORARY_END ".dragon-seeds-tmp"

/* The program tries to save for about one second before it asks the player. */
#define SAVE_TRIES 20
#define SAVE_WAIT_MILLISECONDS 50

#define DIRECTORY_SECTORS 15
#define BROKEN_SECTORS 20 /* the list of sectors that do not work */

typedef struct {
    char *path; /* null: the slot is empty */
    int hasChanged;
    u8 image[CARD_SIZE];
    u8 onDisk[CARD_SIZE]; /* the file, as this program read it or wrote it last */
} CardFile;

static CardFile sFiles[CARD_SLOTS];

u8 CardFile_Checksum(const u8 *sector)
{
    u8 sum = 0;
    int i;

    for (i = 0; i < CARD_SECTOR_SIZE - 1; i++) {
        sum ^= sector[i];
    }
    return sum;
}

void CardFile_MakeEmpty(u8 *image)
{
    int i;

    memset(image, 0, CARD_SIZE);
    image[0] = 'M';
    image[1] = 'C';
    for (i = 1; i <= DIRECTORY_SECTORS + BROKEN_SECTORS; i++) {
        u8 *sector = image + i * CARD_SECTOR_SIZE;

        if (i <= DIRECTORY_SECTORS) {
            sector[0] = 0xA0; /* a free block */
        } else {
            memset(sector, 0xFF, 4); /* no broken sector */
        }
        /* The next block: none. The BIOS leaves these bytes in the second list too. */
        sector[8] = sector[9] = 0xFF;
    }
    for (i = 0; i <= DIRECTORY_SECTORS + BROKEN_SECTORS; i++) {
        image[(i + 1) * CARD_SECTOR_SIZE - 1] = CardFile_Checksum(image + i * CARD_SECTOR_SIZE);
    }
}

/* The complete path, with no symbolic link. The caller frees it. */
static char *FullPath(const char *path)
{
#ifdef _WIN32
    char *full = _fullpath(NULL, path, 0);
#else
    char *full = realpath(path, NULL);
#endif

    if (full == NULL) {
        Platform_Stop("The program cannot find the memory card file %s.", path);
    }
    return full;
}

static int IsSamePath(const char *a, const char *b)
{
#ifdef _WIN32
    /* The file system ignores the case of all letters, and _stricmp only that of A to Z. */
    static WCHAR wide[2][32768]; /* the longest path of Windows */

    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, a, -1, wide[0], 32768) == 0 ||
        MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, b, -1, wide[1], 32768) == 0) {
        Platform_Stop("The program cannot compare the paths %s and %s.", a, b);
    }
    return CompareStringOrdinal(wide[0], -1, wide[1], -1, TRUE) == CSTR_EQUAL;
#else
    return strcmp(a, b) == 0;
#endif
}

/* Read a file that must have the size of a card. The result is 0 if it has another size. */
static int ReadImage(FILE *file, u8 *image)
{
    return fread(image, 1, CARD_SIZE, file) == CARD_SIZE && fgetc(file) == EOF && !ferror(file);
}

/* A card with its format starts with "MC". A card with no format has one value in all bytes. */
static int IsCard(const u8 *image)
{
    return (image[0] == 'M' && image[1] == 'C') || memcmp(image, image + 1, CARD_SIZE - 1) == 0;
}

/* Write IMAGE to a file, and wait until the disk of the host has it. */
static int WriteImage(FILE *file, const u8 *image)
{
    int isGood = fwrite(image, 1, CARD_SIZE, file) == CARD_SIZE && fflush(file) == 0;

#ifdef _WIN32
    isGood = isGood && _commit(_fileno(file)) == 0;
#else
    isGood = isGood && fsync(fileno(file)) == 0;
#endif
    return fclose(file) == 0 && isGood;
}

static void MakeFile(const char *path)
{
    static u8 image[CARD_SIZE];
    FILE *file = fopen(path, "wbx"); /* x: never a file that is there */

    CardFile_MakeEmpty(image);
    if (file == NULL || !WriteImage(file, image)) {
        if (file != NULL) {
            remove(path); /* it is not complete */
        }
        Platform_Stop("The program cannot make the memory card file %s.", path);
    }
    printf("The file %s was not there. The program made a new, empty memory card.\n", path);
}

/* The name of the second file of a save. The caller frees it. */
static char *TemporaryPath(const char *path)
{
    char *temporary = malloc(strlen(path) + sizeof(TEMPORARY_END));

    if (temporary == NULL) {
        Platform_Stop("The program has no memory for the memory card.");
    }
    sprintf(temporary, "%s%s", path, TEMPORARY_END);
    return temporary;
}

/* A save makes a second file in the folder. Find now if that cannot work, not at the first save. */
static void CheckFolder(const char *path)
{
    char *temporary = TemporaryPath(path);
    FILE *file = fopen(temporary, "wb");

    if (file == NULL) {
        Platform_Stop("The program cannot make the file %s. It needs this file to save the memory card. "
                      "Move the memory card file to a folder with a shorter path, or to one where you can make files.",
                      temporary);
    }
    fclose(file);
    remove(temporary);
    free(temporary);
}

void CardFile_Insert(int slot, const char *path)
{
    CardFile *card = &sFiles[slot];
    FILE *file = fopen(path, "rb");

    if (file == NULL && errno == ENOENT) {
        MakeFile(path);
        file = fopen(path, "rb");
    }
    if (file == NULL) {
        Platform_Stop("The program cannot read the memory card file %s.", path);
    }
    if (!ReadImage(file, card->image) || !IsCard(card->image)) {
        Platform_Stop("The file %s is not a memory card. A card file has %d bytes and no header. "
                      "The program did not change the file.", path, CARD_SIZE);
    }
    fclose(file);
    file = fopen(path, "r+b"); /* it changes nothing */
    if (file == NULL) {
        Platform_Stop("The program cannot write the memory card file %s.", path);
    }
    fclose(file);
    memcpy(card->onDisk, card->image, CARD_SIZE);
    card->hasChanged = 0;
    card->path = FullPath(path);
    CheckFolder(card->path);
    if (sFiles[1 - slot].path != NULL && IsSamePath(card->path, sFiles[1 - slot].path)) {
        Platform_Stop("The two slots have the same memory card file %s. Give each slot its own file.", path);
    }
}

int CardFile_IsInserted(int slot)
{
    return sFiles[slot].path != NULL;
}

const u8 *CardFile_Sector(int slot, int sector)
{
    return sFiles[slot].image + sector * CARD_SECTOR_SIZE;
}

void CardFile_Write(int slot, int sector, const u8 *data)
{
    memcpy(sFiles[slot].image + sector * CARD_SECTOR_SIZE, data, CARD_SECTOR_SIZE);
    sFiles[slot].hasChanged = 1;
}

static int Replace(const char *from, const char *to)
{
#ifdef _WIN32
    return MoveFileExA(from, to, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
    return rename(from, to) == 0;
#endif
}

static void WaitForOtherProgram(void)
{
#ifdef _WIN32
    Sleep(SAVE_WAIT_MILLISECONDS);
#else
    static const struct timespec time = { 0, SAVE_WAIT_MILLISECONDS * 1000000L };

    nanosleep(&time, NULL);
#endif
}

/* The result is 0 if the host does not let the program write now. The file then has its old
   state. */
static int TryToSave(const CardFile *card, const char *temporary)
{
    static u8 now[CARD_SIZE];
    FILE *file = fopen(card->path, "rb");

    if (file == NULL && errno != ENOENT) {
        return 0;
    }
    if (file == NULL || !ReadImage(file, now) || memcmp(now, card->onDisk, CARD_SIZE) != 0) {
        Platform_Stop("Another program changed the memory card file %s. "
                      "This program did not write its save, so that the other change is not lost.", card->path);
    }
    fclose(file);
    file = fopen(temporary, "wb");
    if (file == NULL) {
        return 0;
    }
    if (!WriteImage(file, card->image) || !Replace(temporary, card->path)) {
        remove(temporary);
        return 0;
    }
    return 1;
}

/* Another program can have the file open for a short time, for example to make a backup. */
static int TryManyTimes(const CardFile *card, const char *temporary)
{
    int i;

    for (i = 0; i < SAVE_TRIES; i++) {
        if (i > 0) {
            WaitForOtherProgram();
        }
        if (TryToSave(card, temporary)) {
            return 1;
        }
    }
    return 0;
}

void CardFile_Save(int slot)
{
    CardFile *card = &sFiles[slot];
    char *temporary;

    if (card->path == NULL || !card->hasChanged) {
        return;
    }
    temporary = TemporaryPath(card->path);
    while (!TryManyTimes(card, temporary)) {
        if (!Platform_AskAgain("The program cannot write the memory card file %s. The file has its old state. "
                               "Close each program that uses the file, and make sure that the disk is not full. "
                               "Then select \"Try again\".", card->path)) {
            Platform_Stop("The program cannot write the memory card file %s. The file has its old state.", card->path);
        }
    }
    free(temporary);
    memcpy(card->onDisk, card->image, CARD_SIZE);
    card->hasChanged = 0;
}
