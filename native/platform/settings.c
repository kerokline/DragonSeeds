/* The settings of the player (settings.h). */
#include "settings.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "controller.h"
#include "gpu.h"
#include "platform.h"
#include "rule_select.h"
#include "wide_select.h"

#define FILE_NAME "settings.txt"
#define LINE_ROOM (SETTINGS_PATH_ROOM + 64)
#define COUNT(array) (sizeof(array) / sizeof((array)[0]))

/* For a controller, the place of the button counts, not its name: the lower one is the cross. */
const SettingsButton gSettingsButtons[SETTINGS_INPUTS] = {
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
    /* The buttons use all inputs of a usual controller, so the player selects one for this. */
    [SETTINGS_2X_SPEED] = { "2x-speed", "2x speed mode", 0, SDL_SCANCODE_F1, SETTINGS_NONE },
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

/*
 * The ranges are those of CRT-SatPixie. The defaults are those of the preset, with the two changes of the
 * owner's BoF3 PC port: no cut of the edges, because the game has texts there, and dark corners for the full
 * picture and not for 4:3.
 */
const SettingsCrtOption gSettingsCrtOptions[CRT_OPTIONS] = {
    [CRT_TRAIL] = { "trail", "Light trail", 0, 100, 5, 65 },
    [CRT_GAMMA] = { "gamma", "Gamma", 180, 260, 10, 230 },
    [CRT_COLOR_EDGES] = { "color-edges", "Color edges", 0, 500, 10, 70 },
    [CRT_BLUR_ACROSS] = { "blur-across", "Horizontal blur", 0, 500, 25, 0 },
    [CRT_BLUR_DOWN] = { "blur-down", "Vertical blur", 0, 500, 25, 0 },
    [CRT_NATURAL_COLORS] = { "natural-colors", "Natural colors", 0, 1, 1, 1 },
    [CRT_ROLLING_LINES] = { "rolling-lines", "Rolling scan lines", 0, 1, 1, 1 },
    [CRT_DARK_CORNERS] = { "dark-corners", "Dark corners", 0, 1, 1, 1 },
    [CRT_DARK_CORNERS_4_3] = { "dark-corners-4-3", "Dark corners of 4:3", 0, 1, 1, 0 },
    [CRT_GHOST] = { "ghost", "Ghost picture", 0, 1, 1, 0 },
    [CRT_WAVE] = { "wave", "Moving wave", 0, 1, 1, 0 },
    [CRT_CUT_EDGES] = { "cut-edges", "Cut the edges", 0, 1, 1, 0 },
};

/* In the order of CRT_MASK_OFF and so on. */
static const char *const sMasks[CRT_MASKS] = { "off", "lines", "colors" };

/* In the order of FILTER_SHARP and so on. */
static const char *const sFilters[FILTERS] = { "sharp", "smooth", "crt" };

/* In the order of GRAPHICS_AUTOMATIC and so on. */
static const char *const sGraphics[GRAPHICS_COUNT] = { "automatic", "processor", "vulkan", "direct3d12" };

/* In the order of SYNC_VSYNC and so on. */
static const char *const sSyncs[SYNC_COUNT] = { "vsync", "mailbox", "immediate" };

void Settings_SetDefaultControls(Settings *settings)
{
    int i;

    for (i = 0; i < SETTINGS_INPUTS; i++) {
        settings->keys[i] = gSettingsButtons[i].key;
        settings->pads[i] = gSettingsButtons[i].pad;
    }
}

void Settings_SetDefaultCrt(Settings *settings)
{
    int i;

    for (i = 0; i < CRT_OPTIONS; i++) {
        settings->crt[i] = gSettingsCrtOptions[i].value;
    }
    settings->crt_mask = CRT_MASK_OFF;
}

int Settings_ResolutionFromName(const char *name)
{
    return name[0] >= '1' && name[0] <= '0' + GPU_SCALE_MAX && name[1] == '\0' ? name[0] - '0' : 0;
}

int Settings_GraphicsFromName(const char *name)
{
    int i;

    for (i = 0; i < GRAPHICS_COUNT; i++) {
        if (strcmp(sGraphics[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

int Settings_SyncFromName(const char *name)
{
    int i;

    for (i = 0; i < SYNC_COUNT; i++) {
        if (strcmp(sSyncs[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

void Settings_SetDefaults(Settings *settings)
{
    memset(settings, 0, sizeof *settings);
    settings->game = SETTINGS_NONE;
    settings->rules = RULES_RECOMMENDED;
    settings->ratio = WIDE_4_3;
    settings->smooth_battles = 0;
    settings->resolution = 1;
    settings->graphics = GRAPHICS_AUTOMATIC;
    settings->screen_sync = SYNC_VSYNC;
    settings->filter = FILTER_SHARP;
    Settings_SetDefaultCrt(settings);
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

static int SetChoice(int *choice, const char *const *names, int count, const char *value)
{
    for (*choice = 0; *choice < count; (*choice)++) {
        if (strcmp(names[*choice], value) == 0) {
            return 1;
        }
    }
    return 0;
}

static int SetCrtOption(Settings *settings, const char *name, const char *value)
{
    int i;

    if (strcmp(name, "mask") == 0) {
        return SetChoice(&settings->crt_mask, sMasks, CRT_MASKS, value);
    }
    for (i = 0; i < CRT_OPTIONS; i++) {
        const SettingsCrtOption *option = &gSettingsCrtOptions[i];
        double number;
        char *end;

        if (strcmp(option->name, name) != 0) {
            continue;
        }
        if (i >= CRT_SLIDERS) {
            settings->crt[i] = strcmp(value, "yes") == 0;
            return settings->crt[i] || strcmp(value, "no") == 0;
        }
        number = strtod(value, &end) * 100;
        if (end == value || *end != 0 || !(number > option->least - 0.5 && number < option->most + 0.5)) {
            return 0;
        }
        settings->crt[i] = (int)(number + 0.5);
        return 1;
    }
    return 0;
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
    if (strcmp(name, "filter") == 0) {
        return SetChoice(&settings->filter, sFilters, FILTERS, value);
    }
    if (strncmp(name, "crt.", 4) == 0) {
        return SetCrtOption(settings, name + 4, value);
    }
    if (strcmp(name, "ratio") == 0) {
        settings->ratio = Wide_FromName(value);
        return settings->ratio >= 0;
    }
    if (strcmp(name, "smooth-battles") == 0) {
        settings->smooth_battles = strcmp(value, "yes") == 0;
        return settings->smooth_battles || strcmp(value, "no") == 0;
    }
    if (strcmp(name, "resolution") == 0) {
        settings->resolution = Settings_ResolutionFromName(value);
        return settings->resolution != 0;
    }
    if (strcmp(name, "graphics") == 0) {
        i = Settings_GraphicsFromName(value);
        settings->graphics = i < 0 ? GRAPHICS_AUTOMATIC : (Graphics)i;
        return i >= 0;
    }
    if (strcmp(name, "screen-sync") == 0) {
        i = Settings_SyncFromName(value);
        settings->screen_sync = i < 0 ? SYNC_VSYNC : (ScreenSync)i;
        return i >= 0;
    }
    if (strcmp(name, "rules") == 0) {
        settings->rules = Rules_FromName(value);
        return settings->rules >= 0;
    }
    if (!isKey && strncmp(name, "pad.", 4) != 0) {
        return 0;
    }
    for (i = 0; i < SETTINGS_INPUTS; i++) {
        if (strcmp(gSettingsButtons[i].name, name + 4) == 0) {
            return isKey ? SetKey(&settings->keys[i], value) : SetPad(&settings->pads[i], value);
        }
    }
    return 0;
}

/* An older file, or a person, can give a button the input of the 2x speed mode. The button keeps it. */
static void FreeButtons(Settings *settings)
{
    int i;

    for (i = 0; i < SETTINGS_BUTTONS; i++) {
        if (settings->keys[i] == settings->keys[SETTINGS_2X_SPEED]) {
            settings->keys[SETTINGS_2X_SPEED] = SETTINGS_NONE;
        }
        if (settings->pads[i] == settings->pads[SETTINGS_2X_SPEED]) {
            settings->pads[SETTINGS_2X_SPEED] = SETTINGS_NONE;
        }
    }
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
    FreeButtons(settings);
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
    fprintf(file, "smooth-battles = %s\n", settings->smooth_battles ? "yes" : "no");
    fprintf(file, "resolution = %d\n", settings->resolution);
    fprintf(file, "graphics = %s\n", sGraphics[settings->graphics]);
    fprintf(file, "screen-sync = %s\n", sSyncs[settings->screen_sync]);
    fprintf(file, "whole-multiples = %s\n", settings->whole_multiples ? "yes" : "no");
    fprintf(file, "filter = %s\n", sFilters[settings->filter]);
    for (i = 0; i < CRT_OPTIONS; i++) {
        if (i < CRT_SLIDERS) {
            fprintf(file, "crt.%s = %d.%02d\n", gSettingsCrtOptions[i].name, settings->crt[i] / 100, settings->crt[i] % 100);
        } else {
            fprintf(file, "crt.%s = %s\n", gSettingsCrtOptions[i].name, settings->crt[i] ? "yes" : "no");
        }
    }
    fprintf(file, "crt.mask = %s\n", sMasks[settings->crt_mask]);
    fprintf(file, "rules = %s\n", Rules_Name(settings->rules));
    for (i = 0; i < SETTINGS_INPUTS; i++) {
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
