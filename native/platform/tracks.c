/*
 * The music of the game and its names (tracks.h).
 */
#include <errno.h>
#include <stdio.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "platform.h"
#include "tracks.h"

#define FILE_NAME "track-names.txt"
#define PATH_ROOM 1024
#define LINE_ROOM 256

/* The places come from the calls of Snd_LoadBgm and Snd_PlayXa in src/, and the battles from gBattleMusic and
   gVersusMusic. The lengths are the sound sectors of each channel (measured, US; JP has the same two files). */
#define SONG(id, number, name, where) { id, TRACK_PLACE, 0, number, 0, name, where }
#define BATTLE(channel, seconds, name, where) \
    { "all0-" #channel, TRACK_BATTLE, 1, 0x100000 | (channel) << 16, seconds, name, where }
#define SCENE(channel, seconds, name, where) \
    { "all1-" #channel, TRACK_SCENE, 1, (channel) << 16 | 1, seconds, name, where }

const Track gTracks[TRACK_COUNT] = {
    SONG("bgm02", 0, "New game", "The first scenes of a new game"),
    SONG("bgm03", 1, "Story event", "The scenes around the first battle, and a WDC event"),
    SONG("bgm04", 2, "Town map", "The map of the town"),
    SONG("bgm05", 3, "Clone Lab", "The Clone Lab"),
    SONG("bgm06", 4, "Weapon shop", "The weapon shop"),
    SONG("bgm07", 5, "Junk shop", "The junk shop"),
    SONG("bgm08", 6, "Title and forest", "The title, and the forest"),
    SONG("bgm09", 7, "Home", "The home of the player"),
    SONG("bgm10", 8, "Training Center", "The Training Center"),
    SONG("bgm12", 9, "Wager place", "The place of the wager battles"),
    SONG("bgm14", 10, "Tournament", "The tournament, between the battles"),
    SONG("bgm26", 11, "Two-player menus", "The menus of the modes for two players"),
    BATTLE(0, 286, "Battle: wager 2", "Wager opponents 4 and 5, and two players"),
    BATTLE(1, 303, "Battle: wager 1", "Wager opponents 1 to 3, and two players"),
    BATTLE(2, 302, "Battle: Baby", "The Baby division, and two players"),
    BATTLE(3, 296, "Battle: Junior", "The Junior division"),
    BATTLE(4, 264, "Battle: Fighter", "The Fighter division"),
    BATTLE(5, 353, "Battle: rank A", "Rank A below the WDC, the first battle, two players"),
    BATTLE(6, 249, "Battle: WDC", "The WDC, below rank A"),
    BATTLE(7, 386, "Battle: WDC title", "The WDC, rank A"),
    SCENE(0, 115, "Prologue", "The prologue, before the title"),
    SCENE(1, 15, "Victory", "A battle that a player wins"),
    SCENE(2, 11, "Defeat", "A battle that the player loses"),
    SCENE(4, 11, "Draw", "A battle with no winner"),
    SCENE(3, 98, "Ending", "The ending, after a WDC title"),
};

static char sNames[TRACK_COUNT][TRACK_NAME_ROOM]; /* of the player. Empty: none */
static char sPath[PATH_ROOM];

static int Find(const char *id)
{
    int i;

    for (i = 0; i < TRACK_COUNT; i++) {
        if (strcmp(gTracks[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

/* Cut the spaces at the two ends. */
static char *Trim(char *text)
{
    size_t length;

    text += strspn(text, " \t");
    for (length = strlen(text); length > 0 && strchr(" \t\r\n", text[length - 1]) != NULL; length--) {
    }
    text[length] = 0;
    return text;
}

void Tracks_LoadNames(const char *home)
{
    char line[LINE_ROOM];
    FILE *file;
    int number = 0;

    if (snprintf(sPath, sizeof sPath, "%s/" FILE_NAME, home) >= (int)sizeof sPath) {
        Platform_Stop("The name of the folder %s is too long.", home);
    }
    memset(sNames, 0, sizeof sNames);
    file = fopen(sPath, "rb");
    if (file == NULL) {
        if (errno != ENOENT) {
            Platform_Stop("The program cannot read the file %s: %s.", sPath, strerror(errno));
        }
        return;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        int isWhole = strchr(line, '\n') != NULL || feof(file), track = -1;
        char *start = line, *equal, *name = NULL;

        number++;
        if (number == 1 && strncmp(start, "\xEF\xBB\xBF", 3) == 0) { /* some editors write these bytes */
            start += 3;
        }
        start = Trim(start);
        if (isWhole && (*start == 0 || *start == '#')) {
            continue;
        }
        equal = strchr(start, '=');
        if (equal != NULL) {
            *equal = 0;
            name = Trim(equal + 1);
            track = Find(Trim(start));
        }
        if (!isWhole || track < 0 || strlen(name) >= TRACK_NAME_ROOM) {
            Platform_Stop("The line %d of the file %s is not correct. Correct this line, or remove it.\n"
                          "A name has %d characters at most.", number, sPath, TRACK_NAME_ROOM - 1);
        }
        strcpy(sNames[track], name);
    }
    if (ferror(file)) {
        Platform_Stop("The program cannot read the file %s.", sPath);
    }
    fclose(file);
}

const char *Tracks_Name(int track)
{
    return sNames[track][0] != 0 ? sNames[track] : gTracks[track].name;
}

static void Save(void)
{
    char part[PATH_ROOM + 8];
    FILE *file;
    int i;

    /* A second file first, so that a write that fails does not damage the names. */
    snprintf(part, sizeof part, "%s.part", sPath);
    file = fopen(part, "wb");
    if (file == NULL) {
        Platform_Stop("The program cannot write the file %s: %s.", part, strerror(errno));
    }
    fprintf(file, "# The names of the music of Dragon Seeds. The jukebox writes this file.\n");
    for (i = 0; i < TRACK_COUNT; i++) {
        if (sNames[i][0] != 0) {
            fprintf(file, "%s = %s\n", gTracks[i].id, sNames[i]);
        }
    }
    if (ferror(file) | fclose(file)) {
        Platform_Stop("The program cannot write the file %s. Look at the free space of the drive.", part);
    }
    if (!SDL_RenamePath(part, sPath)) {
        Platform_Stop("The program cannot write the file %s: %s.", sPath, SDL_GetError());
    }
}

void Tracks_SetName(int track, const char *name)
{
    char text[TRACK_NAME_ROOM];
    char *start;

    snprintf(text, sizeof text, "%s", name);
    start = Trim(text);
    if (strcmp(start, gTracks[track].name) == 0) {
        start = "";
    }
    if (strcmp(start, sNames[track]) != 0) {
        strcpy(sNames[track], start);
        Save();
    }
}
