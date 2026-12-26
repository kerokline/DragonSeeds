/* The settings of the player (settings.h). */
#include "settings.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "controller.h"
#include "platform.h"
#include "rule_select.h"
#include "wide_select.h"

#define FILE_NAME "settings.txt"
#define LINE_ROOM (SETTINGS_PATH_ROOM + 64)
#define COUNT(array) (sizeof(array) / sizeof((array)[0]))

/* For a controller, the place of the button counts, not its name: the lower one is the cross. */
const SettingsButton gSettingsButtons[SETTINGS_BUTTONS] = {
    { "up", "Up", BUTTON_UP, SDL_SCANCODE_UP, SDL_GAMEPAD_BUTTON_DPAD_UP },
    { "down", "Down", BUTTON_DOWN, SDL_SCANCODE_DOWN, SDL_GAMEPAD_BUTTON_DPAD_DOWN },
    { "left", "Left", BUTTON_LEFT, SDL_SCANCODE_LEFT, SDL_GAMEPAD_BUTTON_DPAD_LEFT },
    { "right", "Right", BUTTON_RIGHT, SDL_SCANCODE_RIGHT, SDL_GAMEPAD_BUTTON_DPAD_RIGHT },
    { "cross", "Cross", BUTTON_CROSS, SDL_SCANCODE_Z, SDL_GAMEPAD_BUTTON_SOUTH },
    { "circle", "Circle", BUTTON_CIRCLE, SDL_SCANCODE_X, SDL_GAMEPAD_BUTTON_EAST },
    { "square", "Square", BUTTON_SQUARE, SDL_SCANCODE_A, SDL_GAMEPAD_BUTTON_WEST },
    { "triangle", "Triangle", BUTTON_TRIANGLE, SDL_SCANCODE_S, SDL_GAMEPAD_BUTTON_NORTH },
    { "l1", "L1", BUTTON_L1, SDL_SCANCODE_Q, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER },
    { "r1", "R1", BUTTON_R1, SDL_SCANCODE_W, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER },
    { "l2", "L2", BUTTON_L2, SDL_SCANCODE_1, SETTINGS_PAD_LEFT_TRIGGER },
    { "r2", "R2", BUTTON_R2, SDL_SCANCODE_2, SETTINGS_PAD_RIGHT_TRIGGER },
    { "l3", "L3", BUTTON_L3, SETTINGS_NONE, SDL_GAMEPAD_BUTTON_LEFT_STICK },
    { "r3", "R3", BUTTON_R3, SETTINGS_NONE, SDL_GAMEPAD_BUTTON_RIGHT_STICK },
    { "start", "Start", BUTTON_START, SDL_SCANCODE_RETURN, SDL_GAMEPAD_BUTTON_START },
    { "select", "Select", BUTTON_SELECT, SDL_SCANCODE_BACKSPACE, SDL_GAMEPAD_BUTTON_BACK },
};

static const struct {
    int pad;
    const char *name, *label;
} sPads[] = {
    { SDL_GAMEPAD_BUTTON_DPAD_UP, "up", "Pad up" },
    { SDL_GAMEPAD_BUTTON_DPAD_DOWN, "down", "Pad down" },
    { SDL_GAMEPAD_BUTTON_DPAD_LEFT, "left", "Pad left" },
    { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, "right", "Pad right" },
    { SDL_GAMEPAD_BUTTON_SOUTH, "south", "Lower" },
    { SDL_GAMEPAD_BUTTON_EAST, "east", "Right" },
    { SDL_GAMEPAD_BUTTON_WEST, "west", "Left" },
    { SDL_GAMEPAD_BUTTON_NORTH, "north", "Upper" },
    { SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, "left-shoulder", "L shoulder" },
    { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, "right-shoulder", "R shoulder" },
    { SETTINGS_PAD_LEFT_TRIGGER, "left-trigger", "L trigger" },
    { SETTINGS_PAD_RIGHT_TRIGGER, "right-trigger", "R trigger" },
    { SDL_GAMEPAD_BUTTON_LEFT_STICK, "left-stick", "L stick" },
    { SDL_GAMEPAD_BUTTON_RIGHT_STICK, "right-stick", "R stick" },
    { SDL_GAMEPAD_BUTTON_START, "start", "Start" },
    { SDL_GAMEPAD_BUTTON_BACK, "back", "Back" },
    { SETTINGS_NONE, "none", "none" },
};

void Settings_SetDefaultControls(Settings *settings)
{
    int i;

    for (i = 0; i < SETTINGS_BUTTONS; i++) {
        settings->keys[i] = gSettingsButtons[i].key;
        settings->pads[i] = gSettingsButtons[i].pad;
    }
}

void Settings_SetDefaults(Settings *settings)
{
    memset(settings, 0, sizeof *settings);
    settings->game = SETTINGS_NONE;
    settings->rules = RULES_RECOMMENDED;
    settings->ratio = WIDE_4_3;
    Settings_SetDefaultControls(settings);
}

const char *Settings_KeyName(int key)
{
    const char *name;

    if (key == SETTINGS_NONE) {
        return "none";
    }
    name = SDL_GetScancodeName((SDL_Scancode)key);
    return name[0] != 0 ? name : NULL;
}

const char *Settings_PadLabel(int pad)
{
    size_t i;

    for (i = 0; i < COUNT(sPads); i++) {
        if (sPads[i].pad == pad) {
            return sPads[i].label;
        }
    }
    return NULL;
}

static void MakePath(char *path, size_t room, const char *home, const char *end)
{
    if ((size_t)snprintf(path, room, "%s/" FILE_NAME "%s", home, end) >= room) {
        Platform_Stop("The name of the home folder is too long: %s.", home);
    }
}

/* -------------------------------------------------------------------- read */

/* The result is 0 if the value is not correct. */
static int SetKey(int *key, const char *value)
{
    if (strcmp(value, "none") == 0) {
        *key = SETTINGS_NONE;
        return 1;
    }
    *key = (int)SDL_GetScancodeFromName(value);
    return *key != SDL_SCANCODE_UNKNOWN;
}

static int SetPad(int *pad, const char *value)
{
    size_t i;

    for (i = 0; i < COUNT(sPads); i++) {
        if (strcmp(sPads[i].name, value) == 0) {
            *pad = sPads[i].pad;
            return 1;
        }
    }
    return 0;
}

static int SetPath(char *path, const char *value)
{
    return snprintf(path, SETTINGS_PATH_ROOM, "%s", value) < SETTINGS_PATH_ROOM;
}

static int SetValue(Settings *settings, const char *name, const char *value)
{
    int i, isKey = strncmp(name, "key.", 4) == 0;

    if (strcmp(name, "disc") == 0) {
        return SetPath(settings->old_disc, value);
    }
    if (strncmp(name, "disc.", 5) == 0) {
        i = Version_Find(name + 5);
        return i >= 0 && SetPath(settings->discs[i], value);
    }
    if (strcmp(name, "game") == 0) {
        settings->game = Version_Find(value);
        return settings->game >= 0;
    }
    if (strcmp(name, "full-screen") == 0) {
        settings->full_screen = strcmp(value, "yes") == 0;
        return settings->full_screen || strcmp(value, "no") == 0;
    }
    if (strcmp(name, "whole-multiples") == 0) {
        settings->whole_multiples = strcmp(value, "yes") == 0;
        return settings->whole_multiples || strcmp(value, "no") == 0;
    }
    if (strcmp(name, "ratio") == 0) {
        settings->ratio = Wide_FromName(value);
        return settings->ratio >= 0;
    }
    if (strcmp(name, "rules") == 0) {
        settings->rules = Rules_FromName(value);
        return settings->rules >= 0;
    }
    if (!isKey && strncmp(name, "pad.", 4) != 0) {
        return 0;
    }
    for (i = 0; i < SETTINGS_BUTTONS; i++) {
        if (strcmp(gSettingsButtons[i].name, name + 4) == 0) {
            return isKey ? SetKey(&settings->keys[i], value) : SetPad(&settings->pads[i], value);
        }
    }
    return 0;
}

void Settings_Load(Settings *settings, const char *home)
{
    char path[SETTINGS_PATH_ROOM], line[LINE_ROOM];
    FILE *file;
    int number = 0;

    Settings_SetDefaults(settings);
    MakePath(path, sizeof path, home, "");
    file = fopen(path, "rb");
    if (file == NULL) {
        if (errno != ENOENT) {
            Platform_Stop("The program cannot read the settings file %s: %s.", path, strerror(errno));
        }
        return;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        size_t length = strcspn(line, "\r\n");
        char *start = line, *equal, *end;

        number++;
        if (line[length] == 0 && !feof(file)) {
            Platform_Stop("The line %d of the settings file %s is too long.", number, path);
        }
        line[length] = 0;
        if (number == 1 && strncmp(start, "\xEF\xBB\xBF", 3) == 0) { /* some editors write these bytes */
            start += 3;
        }
        if (*start == 0 || *start == '#') {
            continue;
        }
        equal = strchr(start, '=');
        if (equal != NULL) {
            for (end = equal; end > start && end[-1] == ' '; end--) {
            }
            *end = 0;
            equal += 1 + strspn(equal + 1, " ");
        }
        if (equal == NULL || !SetValue(settings, start, equal)) {
            Platform_Stop("The line %d of the settings file %s is not correct. Correct this line, or remove it.",
                          number, path);
        }
    }
    if (ferror(file)) {
        Platform_Stop("The program cannot read the settings file %s.", path);
    }
    fclose(file);
}

/* ------------------------------------------------------------------- write */

static const char *PadName(int pad)
{
    size_t i;

    for (i = 0; i < COUNT(sPads); i++) {
        if (sPads[i].pad == pad) {
            return sPads[i].name;
        }
    }
    Platform_Stop("The settings have the controller button %d, which has no name. This is an error of the program.", pad);
}

static void WriteDisc(FILE *file, const char *name, const char *end, const char *disc)
{
    if (disc[0] != 0) {
        fprintf(file, "%s%s = %s\n", name, end, disc);
    }
}

void Settings_Save(const Settings *settings, const char *home)
{
    char path[SETTINGS_PATH_ROOM], part[SETTINGS_PATH_ROOM];
    FILE *file;
    int i;

    for (i = 0; i < DISC_VERSION_COUNT; i++) {
        if (strpbrk(settings->discs[i], "\r\n") != NULL) {
            Platform_Stop("The name of the disc file has a line end. The program cannot use this name.");
        }
    }
    MakePath(path, sizeof path, home, "");
    /* A second file first, so that a write that fails does not damage the settings. */
    MakePath(part, sizeof part, home, ".part");
    file = fopen(part, "wb");
    if (file == NULL) {
        Platform_Stop("The program cannot write the settings file %s: %s.", part, strerror(errno));
    }
    fprintf(file, "# The settings of Dragon Seeds. The launcher writes this file.\n");
    if (settings->game != SETTINGS_NONE) {
        fprintf(file, "game = %s\n", gDiscVersions[settings->game].name);
    }
    for (i = 0; i < DISC_VERSION_COUNT; i++) {
        WriteDisc(file, "disc.", gDiscVersions[i].name, settings->discs[i]);
    }
    WriteDisc(file, "disc", "", settings->old_disc);
    fprintf(file, "full-screen = %s\n", settings->full_screen ? "yes" : "no");
    fprintf(file, "ratio = %s\n", Wide_Name(settings->ratio));
    fprintf(file, "whole-multiples = %s\n", settings->whole_multiples ? "yes" : "no");
    fprintf(file, "rules = %s\n", Rules_Name(settings->rules));
    for (i = 0; i < SETTINGS_BUTTONS; i++) {
        const char *key = Settings_KeyName(settings->keys[i]);

        if (key == NULL) {
            Platform_Stop("The settings have the key %d, which has no name. This is an error of the program.",
                          settings->keys[i]);
        }
        fprintf(file, "key.%s = %s\n", gSettingsButtons[i].name, key);
        fprintf(file, "pad.%s = %s\n", gSettingsButtons[i].name, PadName(settings->pads[i]));
    }
    if (ferror(file) | fclose(file)) {
        Platform_Stop("The program cannot write the settings file %s. Look at the free space of the drive.", part);
    }
    if (!SDL_RenamePath(part, path)) {
        Platform_Stop("The program cannot write the settings file %s: %s.", path, SDL_GetError());
    }
}
