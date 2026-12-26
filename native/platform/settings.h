#ifndef SETTINGS_H
#define SETTINGS_H
/*
 * The settings of the player: the disc files, the selected game, the screen, the rules of play, and the controls of
 * port 1. They are in the file settings.txt of the home folder (home.h). The launcher writes this file, and a person
 * can change it with a text editor. Each line is "NAME = VALUE", or a comment with # at its start:
 *
 *     game = us
 *     disc.us = D:/Games/my disc.cue
 *     full-screen = no
 *     ratio = 16:9
 *     whole-multiples = no
 *     rules = recommended
 *     key.cross = Z
 *     pad.cross = south
 *
 * An older version wrote one file, "disc = FILE", for the two games. The program still reads it.
 *
 * A name that is not there keeps its default value. The value "none" is no key or no button. A line
 * that is not correct stops the program, and the message has its number.
 */

#include "disc_version.h"

#define SETTINGS_BUTTONS 16
#define SETTINGS_PATH_ROOM 1024
#define SETTINGS_NONE (-1)

/* A trigger of a controller of the host. The other numbers in Settings.pads are SDL_GamepadButton. */
#define SETTINGS_PAD_LEFT_TRIGGER 100
#define SETTINGS_PAD_RIGHT_TRIGGER 101

/* One button of the PS1 controller. */
typedef struct {
    const char *name;    /* in the file */
    const char *label;   /* for the player */
    unsigned int button; /* the BUTTON_ bit (controller.h) */
    int key, pad;        /* the default values */
} SettingsButton;

extern const SettingsButton gSettingsButtons[SETTINGS_BUTTONS];

typedef struct {
    int game; /* the place in gDiscVersions, or SETTINGS_NONE */
    /* The disc file of each game, in the order of gDiscVersions. Empty if the player selected none. */
    char discs[DISC_VERSION_COUNT][SETTINGS_PATH_ROOM];
    char old_disc[SETTINGS_PATH_ROOM]; /* of an older version: the file does not tell its game */
    int full_screen;
    int ratio;           /* WIDE_4_3 and so on (wide_select.h) */
    int whole_multiples; /* each pixel of the game has the same size on the screen */
    int rules; /* RULES_ORIGINAL or RULES_RECOMMENDED (rule_select.h) */
    /* In the order of gSettingsButtons. */
    int keys[SETTINGS_BUTTONS]; /* SDL_Scancode, or SETTINGS_NONE */
    int pads[SETTINGS_BUTTONS]; /* SDL_GamepadButton, a trigger, or SETTINGS_NONE */
} Settings;

void Settings_SetDefaults(Settings *settings);
void Settings_SetDefaultControls(Settings *settings);

/* Read the file of the folder HOME. With no file, the settings are the defaults. */
void Settings_Load(Settings *settings, const char *home);

/* Write the file. The folder HOME must be there (Home_MakeFolder). A write that fails keeps the old
   file, and it stops the program with a message. */
void Settings_Save(const Settings *settings, const char *home);

/* The name of a key for the player and for the file: "none" for SETTINGS_NONE, and null for a key
   that has no name. The player cannot use a key with no name. */
const char *Settings_KeyName(int key);

/* The label of a controller button for the player, or null if the program does not know it. */
const char *Settings_PadLabel(int pad);

#endif
