/*
 * The saves of the player: a folder with one file for each save, or the image of a memory card.
 * card_file.h tells how the program keeps them safe.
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

#include <dirent.h>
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

/* A block of a card. Block 0 has the directory, and blocks 1 to 15 have the files. */
#define BLOCK_SIZE 0x2000
#define BLOCKS 15
#define NAME_SIZE 20
#define SAVE_END ".sav"

typedef struct {
    char *path; /* null: the slot is empty */
    int isFolder;
    int hasChanged;
    u8 image[CARD_SIZE];
    u8 onDisk[CARD_SIZE]; /* the card, as this program read it or wrote it last */
} CardFile;

/* A file of the card: one save. */
typedef struct {
    char name[NAME_SIZE + 1];
    int size;
    u8 data[BLOCKS * BLOCK_SIZE];
} SaveFile;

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

/* Read a file that must have SIZE bytes. The result is 0 if it has another size. */
static int ReadBytes(FILE *file, u8 *data, size_t size)
{
    return fread(data, 1, size, file) == size && fgetc(file) == EOF && !ferror(file);
}

/* A card with its format starts with "MC". A card with no format has one value in all bytes. */
static int IsCard(const u8 *image)
{
    return (image[0] == 'M' && image[1] == 'C') || memcmp(image, image + 1, CARD_SIZE - 1) == 0;
}

/* Write SIZE bytes to a file, and wait until the disk of the host has them. */
static int WriteBytes(FILE *file, const u8 *data, size_t size)
{
    int isGood = fwrite(data, 1, size, file) == size && fflush(file) == 0;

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
    if (file == NULL || !WriteBytes(file, image, CARD_SIZE)) {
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

/* The path of the save NAME in a folder. The caller frees it. */
static char *SavePath(const char *folder, const char *name)
{
    size_t size = strlen(folder) + strlen(name) + sizeof("/" SAVE_END);
    char *path = malloc(size);

    if (path == NULL) {
        Platform_Stop("The program has no memory for the saves.");
    }
    snprintf(path, size, "%s/%s%s", folder, name, SAVE_END);
    return path;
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
    if (!ReadBytes(file, card->image, CARD_SIZE) || !IsCard(card->image)) {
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
    card->isFolder = 0;
    card->path = FullPath(path);
    CheckFolder(card->path);
    if (sFiles[1 - slot].path != NULL && IsSamePath(card->path, sFiles[1 - slot].path)) {
        Platform_Stop("The two slots have the same memory card file %s. Give each slot its own file.", path);
    }
}

/* ------------------------------------------------------------- the folder of saves */

static void SetChecksum(u8 *sector)
{
    sector[CARD_SECTOR_SIZE - 1] = CardFile_Checksum(sector);
}

/* The name of a save is also the name of a file of the host. */
static int IsGoodName(const char *name)
{
    size_t length = strspn(name, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_");

    return length > 0 && length <= NAME_SIZE && name[length] == '\0';
}

/* Get the save that starts in the directory entry INDEX of an image. The result is 0 if no save
   starts there. */
static int GetSave(const u8 *image, int index, SaveFile *save)
{
    const u8 *entry = image + (index + 1) * CARD_SECTOR_SIZE;
    int block = index, done;

    if (entry[0] != 0x51) {
        return 0;
    }
    memcpy(save->name, entry + 10, NAME_SIZE);
    save->name[NAME_SIZE] = '\0';
    save->size = entry[4] | entry[5] << 8 | entry[6] << 16 | entry[7] << 24;
    if (save->size <= 0 || save->size > BLOCKS * BLOCK_SIZE || save->size % BLOCK_SIZE != 0) {
        Platform_Stop("The save %s has the size %d. This is an error of the program.", save->name, save->size);
    }
    for (done = 0; done < save->size; done += BLOCK_SIZE) {
        if (block < 0 || block >= BLOCKS) {
            Platform_Stop("The save %s has no block %d. This is an error of the program.", save->name, done / BLOCK_SIZE);
        }
        memcpy(save->data + done, image + (block + 1) * BLOCK_SIZE, BLOCK_SIZE);
        entry = image + (block + 1) * CARD_SECTOR_SIZE;
        block = (s16)(entry[8] | entry[9] << 8);
    }
    return 1;
}

static int FindSave(const u8 *image, const char *name, SaveFile *save)
{
    int i;

    for (i = 0; i < BLOCKS; i++) {
        if (GetSave(image, i, save) && strcmp(save->name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

/* Put a save in the blocks from FIRST. The directory entries are the ones that the BIOS makes. */
static void PutSave(u8 *image, int first, const SaveFile *save)
{
    int count = save->size / BLOCK_SIZE, i;

    for (i = 0; i < count; i++) {
        u8 *entry = image + (first + i + 1) * CARD_SECTOR_SIZE;
        int isLast = i == count - 1, next = isLast ? -1 : first + i + 1;

        entry[0] = i == 0 ? 0x51 : isLast ? 0x53 : 0x52;
        entry[8] = (u8)next;
        entry[9] = (u8)(next >> 8);
        if (i == 0) {
            entry[4] = (u8)save->size;
            entry[5] = (u8)(save->size >> 8);
            entry[6] = (u8)(save->size >> 16);
            memcpy(entry + 10, save->name, strlen(save->name));
        }
        SetChecksum(entry);
    }
    memcpy(image + (first + 1) * BLOCK_SIZE, save->data, (size_t)save->size);
}

static void ReadSave(const char *folder, const char *name, SaveFile *save)
{
    char *path = SavePath(folder, name);
    FILE *file = fopen(path, "rb");
    size_t size;

    if (file == NULL) {
        Platform_Stop("The program cannot read the save file %s.", path);
    }
    strcpy(save->name, name);
    size = fread(save->data, 1, sizeof save->data, file);
    if (ferror(file)) {
        Platform_Stop("The program cannot read the save file %s.", path);
    }
    if (size == 0 || size % BLOCK_SIZE != 0 || fgetc(file) != EOF) {
        Platform_Stop("The file %s is not a save. The size of a save file is %d bytes, or 2 to %d times that. "
                      "The program did not change the file.", path, BLOCK_SIZE, BLOCKS);
    }
    save->size = (int)size;
    fclose(file);
    free(path);
}

static int CompareNames(const void *a, const void *b)
{
    return strcmp(a, b);
}

void CardFile_InsertFolder(int slot, const char *folder)
{
    static SaveFile save;
    CardFile *card = &sFiles[slot];
    char names[BLOCKS][NAME_SIZE + 1];
    int count = 0, blocks = 0, i;
    struct dirent *entry;
    DIR *open = opendir(folder);

    if (open == NULL) {
        Platform_Stop("The program cannot open the folder %s.", folder);
    }
    while ((entry = readdir(open)) != NULL) {
        size_t length = strlen(entry->d_name), end = sizeof(SAVE_END) - 1;
        char name[NAME_SIZE + 1];

        if (length < end || strcmp(entry->d_name + length - end, SAVE_END) != 0) {
            continue; /* not a save */
        }
        length -= end;
        if (length <= NAME_SIZE) {
            memcpy(name, entry->d_name, length);
            name[length] = '\0';
        }
        if (length > NAME_SIZE || !IsGoodName(name)) {
            Platform_Stop("The name of the save file %s/%s is not correct. A name has 1 to %d letters, numbers, "
                          "\"-\" or \"_\" before %s.", folder, entry->d_name, NAME_SIZE, SAVE_END);
        }
        if (count == BLOCKS) {
            Platform_Stop("The folder %s has more than %d saves. The game has no space for more. "
                          "Move some save files to another folder.", folder, BLOCKS);
        }
        strcpy(names[count++], name);
    }
    closedir(open);
    /* The host gives the names in any order. */
    qsort(names, (size_t)count, sizeof names[0], CompareNames);
    CardFile_MakeEmpty(card->image);
    for (i = 0; i < count; i++) {
        ReadSave(folder, names[i], &save);
        if (blocks + save.size / BLOCK_SIZE > BLOCKS) {
            Platform_Stop("The saves in the folder %s are too large. The game has space for %d bytes. "
                          "Move some save files to another folder.", folder, BLOCKS * BLOCK_SIZE);
        }
        PutSave(card->image, blocks, &save);
        blocks += save.size / BLOCK_SIZE;
    }
    memcpy(card->onDisk, card->image, CARD_SIZE);
    card->hasChanged = 0;
    card->isFolder = 1;
    card->path = FullPath(folder);
    {
        char *path = SavePath(card->path, "test");

        CheckFolder(path);
        free(path);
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

/* Bytes in a file. With null, there is no file. */
typedef struct {
    const u8 *data;
    size_t size;
} Content;

/* Change a file from its old content to a new one. The result is 0 if the host does not let the
   program write now. The file then has its old state. */
static int TryToSave(const char *kind, const char *path, const char *temporary, Content old, Content new)
{
    static u8 now[CARD_SIZE];
    FILE *file = fopen(path, "rb");

    if (file == NULL && errno != ENOENT) {
        return 0;
    }
    if ((file == NULL) != (old.data == NULL) ||
        (file != NULL && (!ReadBytes(file, now, old.size) || memcmp(now, old.data, old.size) != 0))) {
        Platform_Stop("Another program changed the %s file %s. "
                      "This program did not write its save, so that the other change is not lost.", kind, path);
    }
    if (file != NULL) {
        fclose(file);
    }
    if (new.data == NULL) {
        return remove(path) == 0;
    }
    file = fopen(temporary, "wb");
    if (file == NULL) {
        return 0;
    }
    if (!WriteBytes(file, new.data, new.size) || !Replace(temporary, path)) {
        remove(temporary);
        return 0;
    }
    return 1;
}

/* Another program can have the file open for a short time, for example to make a backup. */
static int TryManyTimes(const char *kind, const char *path, const char *temporary, Content old, Content new)
{
    int i;

    for (i = 0; i < SAVE_TRIES; i++) {
        if (i > 0) {
            WaitForOtherProgram();
        }
        if (TryToSave(kind, path, temporary, old, new)) {
            return 1;
        }
    }
    return 0;
}

/* KIND is the word for the file in a message. */
static void ChangeFile(const char *kind, const char *path, Content old, Content new)
{
    char *temporary = TemporaryPath(path);

    while (!TryManyTimes(kind, path, temporary, old, new)) {
        if (!Platform_AskAgain("The program cannot write the %s file %s. The file has its old state. "
                               "Close each program that uses the file, and make sure that the disk is not full. "
                               "Then select \"Try again\".", kind, path)) {
            Platform_Stop("The program cannot write the %s file %s. The file has its old state.", kind, path);
        }
    }
    free(temporary);
}

/* Write the saves that changed, and remove the saves that the game deleted. */
static void SaveFolder(const CardFile *card)
{
    static const Content none = { NULL, 0 };
    static SaveFile old, new;
    char *path;
    int i;

    for (i = 0; i < BLOCKS; i++) {
        if (GetSave(card->image, i, &new)) {
            int isOld = FindSave(card->onDisk, new.name, &old);

            if (isOld && old.size == new.size && memcmp(old.data, new.data, (size_t)new.size) == 0) {
                continue;
            }
            if (!IsGoodName(new.name)) {
                Platform_Stop("The game made a save with the name \"%s\". The program cannot make a file with this "
                              "name.", new.name);
            }
            path = SavePath(card->path, new.name);
            ChangeFile("save", path, isOld ? (Content){ old.data, (size_t)old.size } : none,
                       (Content){ new.data, (size_t)new.size });
            free(path);
        }
    }
    for (i = 0; i < BLOCKS; i++) {
        if (GetSave(card->onDisk, i, &old) && !FindSave(card->image, old.name, &new)) {
            path = SavePath(card->path, old.name);
            ChangeFile("save", path, (Content){ old.data, (size_t)old.size }, none);
            free(path);
        }
    }
}

void CardFile_Save(int slot)
{
    CardFile *card = &sFiles[slot];

    if (card->path == NULL || !card->hasChanged) {
        return;
    }
    if (card->isFolder) {
        SaveFolder(card);
    } else {
        ChangeFile("memory card", card->path, (Content){ card->onDisk, CARD_SIZE }, (Content){ card->image, CARD_SIZE });
    }
    memcpy(card->onDisk, card->image, CARD_SIZE);
    card->hasChanged = 0;
}
