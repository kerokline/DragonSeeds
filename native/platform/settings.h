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
 *     resolution = 1
 *     graphics = automatic
 *     screen-sync = vsync
 *     smooth-battles = no
 *     whole-multiples = no
 *     filter = sharp
 *     crt.gamma = 2.30
 *     crt.dark-corners = yes
 *     crt.mask = off
 *     rules = recommended
 *     key.cross = Z
 *     pad.cross = south
 *     key.2x-speed = F1
 *     pad.2x-speed = none
 *
 * An older version wrote one file, "disc = FILE", for the two games. The program still reads it.
 *
 * A name that is not there keeps its default value. The value "none" is no key or no button. A line
 * that is not correct stops the program, and the message has its number.
 */

#include "disc_version.h"

#define SETTINGS_BUTTONS 16
/* The inputs that the player sets: the buttons, and then the ones for the program. */
#define SETTINGS_2X_SPEED SETTINGS_BUTTONS
#define SETTINGS_INPUTS (SETTINGS_BUTTONS + 1)
#define SETTINGS_PATH_ROOM 1024
#define SETTINGS_NONE (-1)

/* A trigger of a controller of the host. The other numbers in Settings.pads are SDL_GamepadButton. */
#define SETTINGS_PAD_LEFT_TRIGGER 100
#define SETTINGS_PAD_RIGHT_TRIGGER 101

/* How the window makes the picture larger. */
enum {
    FILTER_SHARP,  /* each pixel of the game keeps its edges */
    FILTER_SMOOTH, /* soft edges between the pixels */
    FILTER_CRT,    /* an old television (crt.h) */
    FILTERS
};

/* What draws the pictures with a higher resolution, and the pictures between two others (fine_card.h). */
typedef enum {
    GRAPHICS_AUTOMATIC, /* Vulkan, or Direct3D 12, or the processor: the first one that this computer has */
    GRAPHICS_PROCESSOR,
    GRAPHICS_VULKAN,
    GRAPHICS_DIRECT3D12, /* the last one, because only Windows has it */
    GRAPHICS_COUNT
} Graphics;

/* When the screen changes to a new picture (window.c, "The screen"). */
typedef enum {
    SYNC_VSYNC,     /* at a refresh, and the game follows the screen, so each picture gets its own one */
    SYNC_MAILBOX,   /* at a refresh, with the newest picture */
    SYNC_IMMEDIATE, /* at once. In full screen, the screen can show parts of two pictures */
    SYNC_COUNT
} ScreenSync;

/* The options of the CRT filter. Each value is a number of hundredths (65 is 0.65), or 0 and 1 for a switch. */
enum {
    CRT_TRAIL,
    CRT_GAMMA,
    CRT_COLOR_EDGES,
    CRT_BLUR_ACROSS,
    CRT_BLUR_DOWN,
    CRT_SLIDERS, /* the options before this one have a slider, and the others are switches */
    CRT_NATURAL_COLORS = CRT_SLIDERS,
    CRT_ROLLING_LINES,
    CRT_DARK_CORNERS,
    CRT_DARK_CORNERS_4_3,
    CRT_GHOST,
    CRT_WAVE,
    CRT_CUT_EDGES,
    CRT_OPTIONS
};

typedef struct {
    const char *name;  /* in the file, after "crt." */
    const char *label; /* for the player */
    int least, most, step, value; /* VALUE is the default */
} SettingsCrtOption;

extern const SettingsCrtOption gSettingsCrtOptions[CRT_OPTIONS];

/* The mask of the CRT filter: the grid in front of the tube. */
enum { CRT_MASK_OFF, CRT_MASK_LINES, CRT_MASK_COLORS, CRT_MASKS };

/* One button of the PS1 controller, or an input for the program. */
typedef struct {
    const char *name;    /* in the file */
    const char *label;   /* for the player */
    unsigned int button; /* the BUTTON_ bit (controller.h), or 0 for the program */
    int key, pad;        /* the default values */
} SettingsButton;

extern const SettingsButton gSettingsButtons[SETTINGS_INPUTS];

typedef struct {
    int game; /* the place in gDiscVersions, or SETTINGS_NONE */
    /* The disc file of each game, in the order of gDiscVersions. Empty if the player selected none. */
    char discs[DISC_VERSION_COUNT][SETTINGS_PATH_ROOM];
    char old_disc[SETTINGS_PATH_ROOM]; /* of an older version: the file does not tell its game */
    int full_screen;
    int ratio;           /* WIDE_4_3 and so on (wide_select.h) */
    int smooth_battles;  /* one more picture between two of the battles and some scenes (smooth_battle.h) */
    int resolution;      /* the pixels for each pixel of the PS1, in the two directions: 1 to GPU_SCALE_MAX (gpu.h) */
    Graphics graphics;
    ScreenSync screen_sync;
    int whole_multiples; /* each pixel of the game has the same size on the screen (window_drag.h) */
    int filter;          /* FILTER_SHARP and so on */
    int crt[CRT_OPTIONS]; /* in the order of gSettingsCrtOptions */
    int crt_mask;        /* CRT_MASK_OFF and so on */
    int rules; /* RULES_ORIGINAL or RULES_RECOMMENDED (rule_select.h) */
    /* In the order of gSettingsButtons. */
    int keys[SETTINGS_INPUTS]; /* SDL_Scancode, or SETTINGS_NONE */
    int pads[SETTINGS_INPUTS]; /* SDL_GamepadButton, a trigger, or SETTINGS_NONE */
} Settings;

void Settings_SetDefaults(Settings *settings);
void Settings_SetDefaultControls(Settings *settings);
void Settings_SetDefaultCrt(Settings *settings);

/* "1" to "9" give the number, and all others give 0. */
int Settings_ResolutionFromName(const char *name);

/* "automatic", "processor", "vulkan" or "direct3d12". All others give -1. */
int Settings_GraphicsFromName(const char *name);

/* "vsync", "mailbox" or "immediate". All others give -1. */
int Settings_SyncFromName(const char *name);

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
