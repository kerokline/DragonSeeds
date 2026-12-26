/* The home folder of the player, and the preparation of the game data (home.h). */
#include "home.h"

#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#endif

#include "data_load.h"
#include "data_make.h"
#include "disc_files.h"
#include "disc_image.h"
#include "disc_version.h"
#include "platform.h"
#include "sha1.h"

#define PATH_ROOM 1024

/* The part of the work that is done when a step ends. The times are measured (docs/native-data.md). */
#define DISC_CHECKED 0.25
#define GAME_FILES_WRITTEN 0.95
#define FILES_WRITTEN 0.98

static int sDiscIsCorrect;

/* A variable that is not empty, or null. */
static const char *Variable(const char *name)
{
    const char *value = getenv(name);

    return value != NULL && *value != 0 ? value : NULL;
}

const char *Home_Default(void)
{
    static char path[PATH_ROOM];
    const char *home = Variable("RECOMPLAUNCHER_DATA"), *part = "";

    if (home != NULL) {
        return home;
    }
#ifdef _WIN32
    home = Variable("APPDATA");
    part = "/DragonSeeds";
#else
    home = Variable("XDG_DATA_HOME");
    part = "/dragon-seeds";
    if (home == NULL || home[0] != '/') { /* its specification ignores a relative path */
        home = Variable("HOME");
        part = "/.local/share/dragon-seeds";
    }
#endif
    if (home == NULL) {
        return NULL;
    }
    if (snprintf(path, sizeof path, "%s%s", home, part) >= (int)sizeof path) {
        Platform_Stop("The name of the home folder is too long: %s%s.", home, part);
    }
    return path;
}

/* --------------------------------------------------- the lines for a launcher */

static void SayProgress(double done, const char *text)
{
    printf("progress %.2f %s\n", done, text);
    fflush(stdout);
}

/* The message of a stop, in one line. */
static void PrepareStopped(const char *message)
{
    if (!sDiscIsCorrect) {
        printf("wrong-input game ");
    }
    for (; *message != 0; message++) {
        putchar(*message == '\n' ? ' ' : *message);
    }
    putchar('\n');
    fflush(stdout);
    exit(sDiscIsCorrect ? HOME_EXIT_FAILED : HOME_EXIT_WRONG_DISC);
}

void Home_StartPrepare(void)
{
    Platform_SetStopFunction(PrepareStopped);
}

/* ---------------------------------------------------------------- the disc */

static void CheckDisc(void (*progress)(int part, int all))
{
    const DiscVersion *version = Version_Get();
    unsigned char raw[DISC_RAW_SIZE];
    int sector, count = Disc_SectorCount(), step = version->sectors / 20 + 1;
    char is[41];
    Sha1 sha;

    if (count != version->sectors) {
        Platform_Stop("This is the %s game, but the disc file is not complete, or it is not a correct dump. It has "
                      "%d sectors, and it must have %d. Make the disc file again from your disc.",
                      version->is_jp ? "JP" : "US", count, version->sectors);
    }
    Sha1Start(&sha);
    for (sector = 0; sector < count; sector++) {
        if (sector % step == 0) {
            progress(sector, count);
        }
        Disc_ReadRawSector(sector, raw);
        Sha1Add(&sha, raw, sizeof raw);
    }
    Sha1End(&sha, is);
    if (strcmp(is, version->sha1) != 0) {
        Platform_Stop("This is the %s game, but the disc file has an error or a change. Its SHA-1 is %s, and it must "
                      "be %s. Make the disc file again from your disc.", version->is_jp ? "JP" : "US", is, version->sha1);
    }
}

static void NoProgress(int part, int all)
{
    (void)part;
    (void)all;
}

void Home_CheckDisc(void)
{
    CheckDisc(NoProgress);
}

/* -------------------------------------------------------------- the folders */

/* HOME with a part of the path after it. In PART, %s is the disc. */
static void MakePath(char *path, const char *home, const char *part)
{
    int length = snprintf(path, PATH_ROOM, "%s/", home);

    if (length < PATH_ROOM) {
        length += snprintf(path + length, PATH_ROOM - (size_t)length, part, Version_Get()->name);
    }
    if (length >= PATH_ROOM) {
        Platform_Stop("The name of the home folder is too long: %s.", home);
    }
}

void Home_MakeFolder(const char *folder)
{
    char path[PATH_ROOM];
    size_t i, length = strlen(folder);
    struct stat found;

    if (length >= sizeof path) {
        Platform_Stop("The name of the home folder is too long: %s.", folder);
    }
    memcpy(path, folder, length + 1);
    for (i = 1; i <= length; i++) {
        if (folder[i] != '/' && folder[i] != '\\' && folder[i] != 0) {
            continue;
        }
        path[i] = 0;
#ifdef _WIN32
        (void)_mkdir(path);
#else
        (void)mkdir(path, 0777);
#endif
        path[i] = folder[i];
    }
    if (stat(folder, &found) != 0 || !S_ISDIR(found.st_mode)) {
        Platform_Stop("The program cannot make the folder %s: %s.", folder, strerror(errno));
    }
}

const char *Home_SavesFolder(const char *home)
{
    static char folder[PATH_ROOM];

    MakePath(folder, home, "saves");
    Home_MakeFolder(folder);
    return folder;
}

static void RemoveFile(const char *path)
{
    if (remove(path) != 0 && errno != ENOENT) {
        Platform_Stop("The program cannot remove the old file %s: %s.", path, strerror(errno));
    }
}

/* An older version of the program can have other groups, and the loader stops at a file that it
   does not know. The folder has only files that the program made. */
static void RemoveOldData(const char *folder)
{
    char path[PATH_ROOM];
    struct dirent *entry;
    DIR *open = opendir(folder);

    if (open == NULL) {
        Platform_Stop("The program cannot open the folder %s: %s.", folder, strerror(errno));
    }
    while ((entry = readdir(open)) != NULL) {
        size_t length = strlen(entry->d_name);

        if (length < 5 || strcmp(entry->d_name + length - 5, ".json") != 0) {
            continue;
        }
        if ((size_t)snprintf(path, sizeof path, "%s/%s", folder, entry->d_name) >= sizeof path) {
            Platform_Stop("The name of the folder %s is too long.", folder);
        }
        RemoveFile(path);
    }
    closedir(open);
}

/* ---------------------------------------------------------- the ready files */

static void WriteReady(const char *home, const char *part, const char *text)
{
    char path[PATH_ROOM];
    FILE *file;

    MakePath(path, home, part);
    file = fopen(path, "wb");
    if (file == NULL) {
        Platform_Stop("The program cannot write the file %s: %s.", path, strerror(errno));
    }
    fprintf(file, "%s\n", text);
    if (ferror(file) | fclose(file)) {
        Platform_Stop("The program cannot write the file %s. Look at the free space of the drive.", path);
    }
}

/* The three places of the game files (disc_files.h). */
typedef struct {
    char index[PATH_ROOM], shared[PATH_ROOM], own[PATH_ROOM];
} FilePlaces;

static const FilePlaces *GetFilePlaces(const char *home)
{
    static FilePlaces places;

    MakePath(places.index, home, "cache/%s/files.txt");
    MakePath(places.shared, home, "cache/shared/files");
    MakePath(places.own, home, "cache/%s/files");
    return &places;
}

void Home_OpenFiles(const char *home)
{
    const FilePlaces *places = GetFilePlaces(home);

    Disc_OpenFiles(places->index, places->shared, places->own);
}

const char *Home_LastDisc(const char *home)
{
    char path[PATH_ROOM], found[16] = "";
    FILE *file;
    int i;

    if (snprintf(path, sizeof path, "%s/cache/ready.txt", home) >= (int)sizeof path) {
        Platform_Stop("The name of the home folder is too long: %s.", home);
    }
    file = fopen(path, "rb");
    if (file == NULL) {
        return NULL;
    }
    if (fgets(found, sizeof found, file) == NULL) {
        found[0] = 0;
    }
    fclose(file);
    found[strcspn(found, "\r\n")] = 0;
    i = Version_Find(found);
    return i >= 0 ? gDiscVersions[i].name : NULL;
}

int Home_WasPrepared(const char *home, const char *name)
{
    char path[PATH_ROOM];
    struct stat status;

    if (snprintf(path, sizeof path, "%s/cache/%s/ready.txt", home, name) >= (int)sizeof path) {
        Platform_Stop("The name of the home folder is too long: %s.", home);
    }
    return stat(path, &status) == 0;
}

/* 1 if the data files and the game files of this disc are complete, and this version of the program made them. */
static int IsReady(const char *home)
{
    char path[PATH_ROOM], name[32], want[41], found[64] = "";
    const FilePlaces *places = GetFilePlaces(home);
    FILE *file;
    size_t i;

    MakePath(path, home, "cache/%s/ready.txt");
    file = fopen(path, "rb");
    if (file == NULL) {
        return 0;
    }
    if (fgets(found, sizeof found, file) == NULL) {
        found[0] = 0;
    }
    fclose(file);
    found[strcspn(found, "\r\n")] = 0;
    Data_BuildNumber(want);
    if (strcmp(found, want) != 0) {
        return 0;
    }
    for (i = 0; i < gGame->group_count; i++) {
        struct stat status;
        size_t length;

        MakePath(path, home, "cache/%s/data/");
        length = strlen(path);
        Data_GroupFile(gGame->groups[i], name, sizeof name);
        if (length + strlen(name) >= sizeof path) {
            return 0;
        }
        strcpy(path + length, name);
        if (stat(path, &status) != 0) {
            return 0;
        }
    }
    return Disc_FilesAreComplete(places->index, places->shared, places->own);
}

/* Platform_Stop printed the message before this. */
static void DataNotReady(const char *message)
{
    (void)message;
    exit(HOME_EXIT_NOT_READY);
}

const char *Home_DataFolder(const char *home)
{
    static char folder[PATH_ROOM];

    if (!IsReady(home)) {
        Platform_SetStopFunction(DataNotReady);
        Platform_Stop("The game data of this disc is not ready in the folder %s. Run the program one time with "
                      "--prepare.", home);
    }
    MakePath(folder, home, "cache/%s/data");
    return folder;
}

/* ---------------------------------------------------------- the preparation */

static void DiscProgress(int part, int all)
{
    SayProgress(DISC_CHECKED * part / all, "Checking your disc");
}

static void FileProgress(int part, int all)
{
    SayProgress(GAME_FILES_WRITTEN + (FILES_WRITTEN - GAME_FILES_WRITTEN) * part / all, "Making the game data");
}

static void GameFileProgress(int part, int all)
{
    SayProgress(DISC_CHECKED + (GAME_FILES_WRITTEN - DISC_CHECKED) * part / all, "Copying the game files");
}

void Home_Prepare(const char *home)
{
    char path[PATH_ROOM], build[41];
    const FilePlaces *places = GetFilePlaces(home);

    CheckDisc(DiscProgress);
    sDiscIsCorrect = 1;
    if (IsReady(home)) {
        /* The last disc can be the other one. */
        WriteReady(home, "cache/ready.txt", gGame->disc);
        printf("progress 1 Already built\n");
        return;
    }
    MakePath(path, home, "cache/%s/data");
    Home_MakeFolder(path);
    /* First, so that a preparation that stops in the middle is never ready. */
    MakePath(path, home, "cache/ready.txt");
    RemoveFile(path);
    MakePath(path, home, "cache/%s/ready.txt");
    RemoveFile(path);
    Files_Make(places->index, places->shared, places->own, GameFileProgress);
    MakePath(path, home, "cache/%s/data");
    RemoveOldData(path);
    Data_Make(path, FileProgress);
    /* The loader reads each file from the drive again, and it checks each value. */
    SayProgress(FILES_WRITTEN, "Checking the game data");
    Data_Open(path);
    Data_BuildNumber(build);
    WriteReady(home, "cache/%s/ready.txt", build);
    WriteReady(home, "cache/ready.txt", gGame->disc);
    printf("progress 1 The game data is ready\n");
}
