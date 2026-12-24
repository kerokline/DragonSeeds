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
#include <unistd.h>
#endif

#include "card_file.h"
#include "platform.h"

/* The name of the second file. It has the name of this program, so that it is never a file
   of the player. */
#define TEMPORARY_END ".dragon-seeds-tmp"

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
    return _stricmp(a, b) == 0;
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
        Platform_Stop("The program cannot make the memory card file %s.", path);
    }
    printf("The file %s was not there. The program made a new, empty memory card.\n", path);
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

void CardFile_Save(int slot)
{
    static u8 now[CARD_SIZE];
    CardFile *card = &sFiles[slot];
    char *temporary;
    FILE *file;

    if (card->path == NULL || !card->hasChanged) {
        return;
    }
    file = fopen(card->path, "rb");
    if (file == NULL || !ReadImage(file, now) || memcmp(now, card->onDisk, CARD_SIZE) != 0) {
        Platform_Stop("Another program changed the memory card file %s. "
                      "This program did not write its save, so that the other change is not lost.", card->path);
    }
    fclose(file);
    temporary = malloc(strlen(card->path) + sizeof(TEMPORARY_END));
    if (temporary == NULL) {
        Platform_Stop("The program has no memory for the memory card.");
    }
    sprintf(temporary, "%s%s", card->path, TEMPORARY_END);
    file = fopen(temporary, "wb");
    if (file == NULL || !WriteImage(file, card->image) || !Replace(temporary, card->path)) {
        remove(temporary);
        Platform_Stop("The program cannot write the memory card file %s. The file has its old state.", card->path);
    }
    free(temporary);
    memcpy(card->onDisk, card->image, CARD_SIZE);
    card->hasChanged = 0;
}
