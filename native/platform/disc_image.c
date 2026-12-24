/*
 * The disc of the player (disc_image.h).
 */
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#endif

#include "disc_image.h"
#include "platform.h"

#define PATH_SIZE 4096

/* The limits of CdSearchFile, read from the library code (LIBCD ISO9660). */
#define FOLDER_LEVELS 8
#define FOLDER_COUNT 128
#define FILE_COUNT 64
#define NAME_COMPARE 12

static FILE *sFile;
static char sPath[PATH_SIZE];
static int sSectors;

int Disc_IsOpen(void)
{
    return sFile != NULL;
}

int Disc_SectorCount(void)
{
    return sSectors;
}

static int HasEnd(const char *text, const char *end)
{
    size_t length = strlen(text), count = strlen(end), i;

    if (length < count) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (tolower((unsigned char)text[length - count + i]) != end[i]) {
            return 0;
        }
    }
    return 1;
}

static int IsAbsolute(const char *path)
{
    return path[0] == '/' || path[0] == '\\' || (path[0] != '\0' && path[1] == ':');
}

/* The paths of the program are UTF-8. On Windows, an old program can write a .cue file in the
   code page of the computer. Change NAME to UTF-8 then. */
static void MakeUtf8(char *name, const char *cue)
{
#ifdef _WIN32
    static WCHAR wide[PATH_SIZE];
    DWORD page = 0;

    if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, name, -1, wide, PATH_SIZE) != 0) {
        return;
    }
    /* GetACP gives the code page of the program, not that of the computer. */
    if (GetLocaleInfoEx(LOCALE_NAME_SYSTEM_DEFAULT, LOCALE_IDEFAULTANSICODEPAGE | LOCALE_RETURN_NUMBER, (WCHAR *)&page,
                        sizeof(page) / sizeof(WCHAR)) == 0 ||
        MultiByteToWideChar(page, MB_ERR_INVALID_CHARS, name, -1, wide, PATH_SIZE) == 0 ||
        WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, wide, -1, name, PATH_SIZE, NULL, NULL) == 0) {
        Platform_Stop("The disc file %s has a file name that the program cannot read. Save it as UTF-8.", cue);
    }
#else
    (void)name;
    (void)cue;
#endif
}

/* Put the path of the .bin file that a .cue file names in sPath. */
static void ReadCue(const char *cue)
{
    FILE *file = fopen(cue, "r");
    char line[PATH_SIZE], name[PATH_SIZE], mode[32];
    size_t folder = strlen(cue);
    int files = 0, tracks = 0, dataTracks = 0, number;

    if (file == NULL) {
        Platform_Stop("The program cannot open the disc file %s.", cue);
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        const char *text = line + strspn(line, " \t");

        if (sscanf(text, "FILE \"%4095[^\"]\"", name) == 1) {
            files++;
        } else if (sscanf(text, "TRACK %d %31s", &number, mode) == 2) {
            tracks++;
            dataTracks += strcmp(mode, "MODE2/2352") == 0;
        }
    }
    fclose(file);
    if (files != 1 || tracks != 1 || dataTracks != 1) {
        Platform_Stop("The disc file %s is not correct. It must name one file with one track, "
                      "and the track must be MODE2/2352.", cue);
    }
    MakeUtf8(name, cue);
    while (folder > 0 && cue[folder - 1] != '/' && cue[folder - 1] != '\\') {
        folder--;
    }
    if (IsAbsolute(name)) {
        folder = 0;
    }
    if (folder + strlen(name) >= sizeof(sPath)) {
        Platform_Stop("The path of the disc file %s is too long.", cue);
    }
    memcpy(sPath, cue, folder);
    strcpy(sPath + folder, name);
}

void Disc_Open(const char *path)
{
    long size;

    if (sFile != NULL) {
        Platform_Stop("The program opened a disc two times.");
    }
    if (HasEnd(path, ".cue")) {
        ReadCue(path);
    } else {
        if (strlen(path) >= sizeof(sPath)) {
            Platform_Stop("The path of the disc file %s is too long.", path);
        }
        strcpy(sPath, path);
    }
    sFile = fopen(sPath, "rb");
    if (sFile == NULL) {
        Platform_Stop("The program cannot open the disc file %s.", sPath);
    }
    if (fseek(sFile, 0, SEEK_END) != 0 || (size = ftell(sFile)) <= 0 || size % DISC_RAW_SIZE != 0) {
        Platform_Stop("The disc file %s is not correct. Its size must be a multiple of %d bytes. "
                      "Use the .cue file or the .bin file of a raw dump.", sPath, DISC_RAW_SIZE);
    }
    sSectors = (int)(size / DISC_RAW_SIZE);
}

static unsigned char Bcd(int value)
{
    return (unsigned char)(value / 10 << 4 | value % 10);
}

void Disc_ReadRawSector(int sector, unsigned char *raw)
{
    static const unsigned char sync[12] = { 0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 };
    int time = sector + DISC_START_GAP;

    if (sFile == NULL) {
        Platform_Stop("The program has no disc.");
    }
    if (sector < 0 || sector >= sSectors) {
        Platform_Stop("The game read the sector %d. The disc file has %d sectors.", sector, sSectors);
    }
    if (fseek(sFile, (long)sector * DISC_RAW_SIZE, SEEK_SET) != 0 || fread(raw, 1, DISC_RAW_SIZE, sFile) != DISC_RAW_SIZE) {
        Platform_Stop("The program cannot read the sector %d of the disc file %s.", sector, sPath);
    }
    /* The header has the position and the mode. LIBCD compares the position too. */
    if (memcmp(raw, sync, sizeof(sync)) != 0 || raw[12] != Bcd(time / (60 * 75)) ||
        raw[13] != Bcd(time / 75 % 60) || raw[14] != Bcd(time % 75) || raw[15] != 2) {
        Platform_Stop("The sector %d of the disc file %s is damaged: its header is not correct.", sector, sPath);
    }
}

int Disc_ReadSector(int sector, unsigned char *data)
{
    unsigned char raw[DISC_RAW_SIZE];

    Disc_ReadRawSector(sector, raw);
    memcpy(data, raw + DISC_RAW_DATA, DISC_SECTOR_SIZE);
    return raw[DISC_RAW_SUBMODE];
}

static unsigned int Get32(const unsigned char *from)
{
    return from[0] | (unsigned int)from[1] << 8 | (unsigned int)from[2] << 16 | (unsigned int)from[3] << 24;
}

/* The number of the folder NAME in the folder PARENT, or 0. The numbers start at 1.
   SECTOR gets its place. The path table is one sector here, as in the library. */
static int FindFolder(const unsigned char *table, int parent, const char *name, int *sector)
{
    int at = 0, number;

    for (number = 1; number <= FOLDER_COUNT && at + 8 <= DISC_SECTOR_SIZE && table[at] != 0; number++) {
        size_t length = table[at];

        if (at + 8 + (int)length > DISC_SECTOR_SIZE) {
            break;
        }
        if ((name == NULL && number == 1) ||
            (name != NULL && table[at + 6] == parent && strlen(name) == length &&
             memcmp(table + at + 8, name, length) == 0)) {
            *sector = (int)Get32(table + at + 2);
            return number;
        }
        at += 8 + (int)(length + (length & 1));
    }
    return 0;
}

int Disc_FindFile(const char *path, DiscFile *file)
{
    unsigned char table[DISC_SECTOR_SIZE], folder[DISC_SECTOR_SIZE];
    char part[32];
    int parent, sector = 0, level, entry, at = 0;

    Disc_ReadSector(16, folder);
    if (memcmp(folder + 1, "CD001", 5) != 0) {
        Platform_Stop("The disc file %s has no ISO 9660 file system.", sPath);
    }
    Disc_ReadSector((int)Get32(folder + 0x8C), table);
    if (path[0] != '\\') {
        return 0;
    }
    path++;
    parent = FindFolder(table, 1, NULL, &sector);
    for (level = 0;; level++) {
        size_t length = strcspn(path, "\\");

        if (level == FOLDER_LEVELS || length == 0 || length >= sizeof(part)) {
            return 0;
        }
        memcpy(part, path, length);
        part[length] = '\0';
        path += length;
        if (*path == '\0') {
            break;
        }
        path++;
        parent = FindFolder(table, parent, part, &sector);
        if (parent == 0) {
            return 0;
        }
    }
    Disc_ReadSector(sector, folder);
    for (entry = 0; entry < FILE_COUNT && at + 34 <= DISC_SECTOR_SIZE && folder[at] != 0; entry++) {
        size_t length = folder[at + 32];
        char name[DISC_SECTOR_SIZE];

        if (at + 33 + length > DISC_SECTOR_SIZE) {
            break;
        }
        memcpy(name, folder + at + 33, length);
        name[length] = '\0';
        /* The first two entries are the folder and its parent. */
        if (entry >= 2 && strncmp(name, part, NAME_COMPARE) == 0) {
            file->sector = (int)Get32(folder + at + 2);
            file->size = Get32(folder + at + 10);
            memset(file->name, 0, sizeof(file->name));
            strncpy(file->name, name, sizeof(file->name) - 1);
            return 1;
        }
        at += folder[at];
    }
    return 0;
}
