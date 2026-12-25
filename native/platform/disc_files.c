/* The game files of the cache (disc_files.h). */
#include "disc_files.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "disc_image.h"
#include "disc_version.h"
#include "home.h"
#include "libgpu_font.h"
#include "platform.h"
#include "sha1.h"

#define PATH_ROOM 1024
#define FILE_MAX 400
#define SUBMODE_FORM2 0x20

typedef struct {
    int sector, count;
    unsigned int size;
    char path[32];
} Found;

static Found sFound[FILE_MAX];
static int sFoundCount;

/* The files that are not the same on the two discs (docs/discs.md). Each other file is shared. */
static const char *const sOwnFiles[] = {
    "DRATOC.TBL",  "SYSTEM.CNF",  "CD/EC.DAT",   "CD/EC/EC.DAT", "DT/AK.DAT",   "DT/C0.DAT",
    "DT/D0.DAT",   "DT/END.DAT",  "DT/G0.DAT",   "DT/L0.DAT",    "DT/S100.DAT", "DT/S102.DAT",
    "DT/S107.DAT", "DT/S2.DAT",   "DT/V0.DAT",   "XA/ALL2.XA",   "XA/ALL3.XA",  "SND/SE/SCENE.VB",
    "SND/SE/SCENE.VH",
};

/* The disc has this file only to fill its space. No code of the game has its name. */
#define FILLER_FILE "DUMMY.DAT"

static unsigned int Get32(const unsigned char *from)
{
    return from[0] | (unsigned int)from[1] << 8 | (unsigned int)from[2] << 16 | (unsigned int)from[3] << 24;
}

/* Put each file of a folder of the disc in sFound. */
static void FindFiles(int sector, unsigned int size, const char *folder, int depth)
{
    unsigned char data[DISC_SECTOR_SIZE];
    unsigned int done, at;

    for (done = 0; done < size; done += DISC_SECTOR_SIZE, sector++) {
        Disc_ReadSector(sector, data);
        for (at = 0; at + 34 <= DISC_SECTOR_SIZE && data[at] != 0; at += data[at]) {
            const unsigned char *entry = data + at;
            char path[sizeof sFound[0].path];
            int length = entry[32], n;

            if (at + 33 + (unsigned int)length > DISC_SECTOR_SIZE) {
                Platform_Stop("A folder of this disc is not correct.");
            }
            if (length == 1 && entry[33] <= 1) {
                continue; /* the folder and its parent */
            }
            for (n = 0; n < length && entry[33 + n] != ';'; n++) {
            }
            if (snprintf(path, sizeof path, "%s%.*s%s", folder, n, (const char *)entry + 33, entry[25] & 2 ? "/" : "") >=
                    (int)sizeof path || depth > 4 || sFoundCount == FILE_MAX) {
                Platform_Stop("The disc has more files than this program knows.");
            }
            if (entry[25] & 2) {
                FindFiles((int)Get32(entry + 2), Get32(entry + 10), path, depth + 1);
                continue;
            }
            sFound[sFoundCount].sector = (int)Get32(entry + 2);
            sFound[sFoundCount].size = Get32(entry + 10);
            sFound[sFoundCount].count = (int)((sFound[sFoundCount].size + DISC_SECTOR_SIZE - 1) / DISC_SECTOR_SIZE);
            strcpy(sFound[sFoundCount++].path, path);
        }
    }
}

static int BySector(const void *a, const void *b)
{
    return ((const Found *)a)->sector - ((const Found *)b)->sector;
}

static int IsOwn(const char *path)
{
    size_t i;

    for (i = 0; i < sizeof sOwnFiles / sizeof sOwnFiles[0]; i++) {
        if (strcmp(path, sOwnFiles[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

static int IsCode(const char *path)
{
    size_t length = strlen(path);
    const char *boot = Version_Get()->boot_file + 1; /* after the "\\" */

    return strncmp(path, "JOB/", 4) == 0 || (strncmp(path, boot, length) == 0 && boot[length] == ';');
}

/* 1 if the file is there, and its SHA-1 is SUM. */
static int IsSame(const char *path, const char *sum)
{
    static unsigned char data[0x10000];
    FILE *file = fopen(path, "rb");
    size_t count;
    char is[41];
    int isGood;
    Sha1 sha;

    if (file == NULL) {
        return 0;
    }
    Sha1Start(&sha);
    while ((count = fread(data, 1, sizeof data, file)) > 0) {
        Sha1Add(&sha, data, (unsigned int)count);
    }
    isGood = !ferror(file);
    fclose(file);
    Sha1End(&sha, is);
    return isGood && strcmp(is, sum) == 0;
}

/* Read one file of the disc. SUM gets its SHA-1. If OUT is not null, it gets the bytes. */
static void ReadFound(const Found *found, int isStream, FILE *out, char *sum)
{
    unsigned char raw[DISC_RAW_SIZE];
    unsigned int left = found->size, count;
    Sha1 sha;
    int i;

    Sha1Start(&sha);
    for (i = 0; i < found->count; i++) {
        const unsigned char *from = raw + (isStream ? DISC_RAW_SUBHEADER : DISC_RAW_DATA);

        Disc_ReadRawSector(found->sector + i, raw);
        count = isStream ? DISC_STREAM_SIZE : left < DISC_SECTOR_SIZE ? left : DISC_SECTOR_SIZE;
        left -= left < DISC_SECTOR_SIZE ? left : DISC_SECTOR_SIZE;
        Sha1Add(&sha, from, count);
        if (out != NULL) {
            fwrite(from, 1, count, out); /* the caller tests for an error */
        }
    }
    Sha1End(&sha, sum);
}

static int IsStream(const Found *found)
{
    unsigned char raw[DISC_RAW_SIZE];
    int i;

    /* A stream has a sound in its first sectors: the sound must be there in time. */
    for (i = 0; i < found->count && i < 32; i++) {
        Disc_ReadRawSector(found->sector + i, raw);
        if (raw[DISC_RAW_SUBMODE] & (DISC_SUBMODE_AUDIO | SUBMODE_FORM2)) {
            return 1;
        }
    }
    return 0;
}

static FILE *OpenNew(const char *path)
{
    FILE *file = fopen(path, "wb");

    if (file == NULL) {
        Platform_Stop("The program cannot write the file %s: %s.", path, strerror(errno));
    }
    return file;
}

static void CloseNew(FILE *file, const char *path)
{
    if (ferror(file) | fclose(file)) {
        Platform_Stop("The program cannot write the file %s. Look at the free space of the drive.", path);
    }
}

/* Put the new file in its place. The old one stays until the new one is complete. */
static void Replace(const char *from, const char *path)
{
#ifdef _WIN32
    if (remove(path) != 0 && errno != ENOENT) { /* rename does not write over a file there */
        Platform_Stop("The program cannot replace the file %s: %s.", path, strerror(errno));
    }
#endif
    if (rename(from, path) != 0) {
        Platform_Stop("The program cannot write the file %s: %s.", path, strerror(errno));
    }
}

/* The path of a file on the host, and its folder. */
static void MakePlace(char *path, const char *folder, const char *name)
{
    char *end;

    if (snprintf(path, PATH_ROOM, "%s/%s", folder, name) >= PATH_ROOM - 4) {
        Platform_Stop("The name of the folder %s is too long.", folder);
    }
    end = strrchr(path, '/');
    *end = 0;
    Home_MakeFolder(path);
    *end = '/';
}

static void MakeFile(const Found *found, int isStream, const char *folder, char *sum)
{
    char path[PATH_ROOM], part[PATH_ROOM + 4];
    FILE *file;

    MakePlace(path, folder, found->path);
    ReadFound(found, isStream, NULL, sum);
    if (IsSame(path, sum)) {
        return;
    }
    snprintf(part, sizeof part, "%s.new", path);
    file = OpenNew(part);
    ReadFound(found, isStream, file, sum);
    CloseNew(file, part);
    if (!IsSame(part, sum)) {
        Platform_Stop("The file %s is not the same after the program wrote it. Look at the drive.", part);
    }
    Replace(part, path);
}

static void MakeFont(const char *folder, char *sum)
{
    unsigned char font[FONT_SIZE];
    char path[PATH_ROOM], part[PATH_ROOM + 4];
    FILE *file;
    Sha1 sha;

    Font_Read(font);
    Sha1Start(&sha);
    Sha1Add(&sha, font, FONT_SIZE);
    Sha1End(&sha, sum);
    MakePlace(path, folder, "FONT.BIN");
    if (IsSame(path, sum)) {
        return;
    }
    snprintf(part, sizeof part, "%s.new", path);
    file = OpenNew(part);
    fwrite(font, 1, sizeof font, file);
    CloseNew(file, part);
    Replace(part, path);
}

void Files_Make(const char *index, const char *shared, const char *own, void (*progress)(int part, int all))
{
    unsigned char data[DISC_SECTOR_SIZE];
    int i, count = 0, done = 0, all = 0;
    char part[PATH_ROOM], sum[41];
    FILE *out;

    if (snprintf(part, sizeof part, "%s.new", index) >= (int)sizeof part) {
        Platform_Stop("The name of the file %s is too long.", index);
    }
    sFoundCount = 0;
    Disc_ReadSector(16, data);
    FindFiles((int)Get32(data + 156 + 2), Get32(data + 156 + 10), "", 0);
    qsort(sFound, (size_t)sFoundCount, sizeof sFound[0], BySector);
    for (i = 0; i < sFoundCount; i++) {
        all += strcmp(sFound[i].path, FILLER_FILE) == 0 ? 0 : sFound[i].count;
    }
    out = OpenNew(part);
    fprintf(out, DISC_INDEX_START "\nsectors %d\n", Disc_SectorCount());
    for (i = 0; i < sFoundCount; i++) {
        const Found *found = &sFound[i];
        int isOwn = IsOwn(found->path), isStream, isCode = IsCode(found->path);

        if (strcmp(found->path, FILLER_FILE) == 0) {
            continue;
        }
        progress(done, all);
        done += found->count;
        isStream = !isCode && IsStream(found);
        if (isCode) {
            ReadFound(found, 0, NULL, sum);
        } else {
            MakeFile(found, isStream, isOwn ? own : shared, sum);
        }
        fprintf(out, "%d %u %s %s %s %s\n", found->sector, found->size, isCode ? "code" : isStream ? "stream" : "file",
                isOwn || isCode ? "own" : "shared", sum, found->path);
        count++;
    }
    /* The letters are a part of the exe. Their place is after the end of the disc. */
    MakeFont(shared, sum);
    fprintf(out, "%d %d file shared %s FONT.BIN\nend %d\n", Disc_SectorCount(), FONT_SIZE, sum, count + 1);
    CloseNew(out, part);
    Replace(part, index);
}
