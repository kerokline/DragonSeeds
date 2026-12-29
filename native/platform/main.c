/*
 * The start of the native program.
 *
 * The program has the game of the two discs. The build compiles the game C one time for
 * each disc, and tools/native/names.py gives each name the prefix us_ or jp_. The disc of
 * the player selects the game.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "card_file.h"
#include "data_load.h"
#include "disc_image.h"
#include "disc_version.h"
#include "display.h"
#include "frame_clock.h"
#include "gallery.h"
#include "gpu.h"
#include "home.h"
#include "input_file.h"
#include "jukebox.h"
#include "launcher.h"
#include "libpad.h"
#include "media_file.h"
#include "overlay.h"
#include "platform.h"
#include "rule_select.h"
#include "fine_card.h"
#include "settings.h"
#include "picture_jobs.h"
#include "renderer.h"
#include "smooth_battle.h"
#include "sort_log.h"
#include "sound.h"
#include "sound_log.h"
#include "state_file.h"
#include "wide_select.h"
#include "window.h"

#define EXIT_WRONG_OPTIONS 2

void us_Game_Main(void);
void jp_Game_Main(void);

/* In the order of gDiscVersions. */
static const struct {
    const GameSet *game;
    void (*start)(void);
    const GalleryGame *gallery;
    const JukeboxGame *jukebox;
} sGames[DISC_VERSION_COUNT] = {
    { &gGame_us, us_Game_Main, &us_gGallery, &us_gJukebox },
    { &gGame_jp, jp_Game_Main, &jp_gGallery, &jp_gJukebox },
};
static void (*sStart)(void);
static const GalleryGame *sGallery;
static const JukeboxGame *sJukebox;

/* The result is 0 if there is no such disc. */
static int SelectGame(const char *disc)
{
    size_t i;

    if (!Version_Select(disc)) {
        return 0;
    }
    for (i = 0; i < DISC_VERSION_COUNT; i++) {
        if (strcmp(sGames[i].game->disc, disc) == 0) {
            gGame = sGames[i].game;
            sStart = sGames[i].start;
            sGallery = sGames[i].gallery;
            sJukebox = sGames[i].jukebox;
            return 1;
        }
    }
    Platform_Stop("The program has no game for the disc %s. This is an error of the build.", disc);
}

/* The boot file tells which disc it is (docs/discs.md). */
static void SelectGameOfDisc(const char *path)
{
    DiscFile boot;
    size_t i;

    for (i = 0; i < DISC_VERSION_COUNT; i++) {
        if (Disc_FindFile(gDiscVersions[i].boot_file, &boot)) {
            SelectGame(gDiscVersions[i].name);
            return;
        }
    }
    Platform_Stop("The disc %s is not a disc of Dragon Seeds. The program needs the disc with the file %s (US)\n"
                  "or the file %s (JP).", path, &gDiscVersions[0].boot_file[1], &gDiscVersions[1].boot_file[1]);
}

static void PrintHelp(FILE *out)
{
    fprintf(out,
            "dragon-seeds [--home HOME]\n"
            "    Open the launcher. It selects your disc, sets the controls and starts the game.\n"
            "dragon-seeds --prepare --disc DISC --home HOME\n"
            "    Check your disc, and make the game data from it. Do this one time before the first\n"
            "    game. DISC is the .cue file of your disc, or its .bin file. It can be the US disc or\n"
            "    the JP disc. HOME is the folder for all that the program makes. The program makes this\n"
            "    folder if it is not there. If the game data is ready, the program does not make it\n"
            "    again. The program does not change the disc file.\n"
            "    Without --home, HOME is the folder in the variable RECOMPLAUNCHER_DATA. If there is no\n"
            "    such variable, it is a folder for your user:\n"
            "    Windows: %%APPDATA%%\\DragonSeeds\n"
            "    Linux: ~/.local/share/dragon-seeds\n"
            "dragon-seeds --home HOME [--game us|jp] [--window] [the other options below]\n"
            "    Start the game with the game data in HOME. The game does not need the disc file. Without\n"
            "    --game, it is the game of the last disc that you prepared. With --disc DISC in place of\n"
            "    --game, the program reads the disc file and not the game files in HOME. Your\n"
            "    saves are in HOME, in the folder saves. Each save is one file. For the game, they are\n"
            "    on the memory card in slot 1.\n"
            "dragon-seeds --check-dump DISC\n"
            "    Check your disc, and make nothing.\n"
            "dragon-seeds --data FOLDER --disc DISC [--sound-log FILE] [--gpu-log FILE] [--sort-log FILE]\n"
            "                [--window] [--input FILE] [--frames COUNT] [--picture FILE [--picture-passes PASSES]]\n"
            "                [--wave FILE]\n"
            "                [--card1 FILE] [--card2 FILE] [--state FILE [--state-passes PASSES]]\n"
            "                [--media FILE [--media-passes PASSES] [--media-times FILE [--media-late COUNT]]]\n"
            "    Start the game with the data files in FOLDER. The data files must come from the same\n"
            "    disc.\n"
            "    With --wave, the program writes its sound to FILE, a WAV file.\n"
            "    With --sound-log, it writes each call of a sound function to FILE.\n"
            "    With --gpu-log, it writes each word for the GPU to FILE.\n"
            "    tools/native/gpulog.py compares that file with a record of the emulator.\n"
            "    With --sort-log, it writes the place of each sprite, box and polygon to FILE.\n"
            "    tools/native/slide_report.py reads that file.\n"
            "    With --state, it writes the objects of the game to FILE, in some passes of the\n"
            "    main loop. tools/native/state.py compares that file with a record of the\n"
            "    emulator. PASSES is FIRST-LAST/STEP. For example, 100-900/10 is each tenth pass\n"
            "    from 100 to 900. Without --state-passes, it is 1-999999/50.\n"
            "    With --media, it writes a hash of the GPU words, the sound calls and some pictures to\n"
            "    FILE. tools/native/media.py compares that file with a record of the emulator.\n"
            "    --media-passes selects the pictures, as --state-passes. --media-times gives the record of\n"
            "    the emulator, and the program then waits as long for the disc as the emulator did.\n"
            "    COUNT is how late it can be before it waits, in quarters of a frame (6 if not given).\n"
            "    With --window, the game runs in a window with sound, at its normal speed. If not, it has no\n"
            "    window, and it runs as fast as it can. The keyboard is the controller in port 1:\n"
            "    the arrows, Z (cross), X (circle), A (square), S (triangle), Q (L1), W (R1),\n"
            "    1 (L2), 2 (R2), Enter (start), Backspace (select). The first controller of your\n"
            "    computer is also in port 1, and the second one is in port 2. F11 changes\n"
            "    between the window and the full screen. F1 turns the 2x speed mode on and off.\n"
            "    You can change the controls in the\n"
            "    launcher. With --data, the game always uses the controls above.\n"
            "    With --rules original, the game plays as on its disc. With --rules recommended, it has\n"
            "    our improvements, for example more skips. Without --rules, the launcher selects this.\n"
            "    With --data or --input, it is then original. For a check, give names of single rules:\n"
            "    caught-dragon, skip-logo, skip-demo, skip-ending, wdc-lines, trade-music, dragon-names,\n"
            "    random-dragons, shared-names. Put a comma between them.\n"
            "    With --ratio 16:10, 16:9 or 21:9, the picture is wide in the battles. In the scenes, the\n"
            "    persons, the menus and the texts go to its edges. All other parts of the game keep their\n"
            "    picture, and the two sides are black. Without --ratio, --window with --home\n"
            "    uses the ratio of the settings. With --data or --input, the ratio is then 4:3.\n"
            "    With --smooth-battles yes, the program draws one more picture between two pictures of a\n"
            "    battle, and two in an evade. The fighters, the effects, the camera and the arena then\n"
            "    move 60 times a second. The title, the prologue, the name entry, the scenes of the town, the\n"
            "    training games and the two-player menus also do this. The game does not change.\n"
            "    --picture-passes also writes these pictures.\n"
            "    Without this option, --window with --home uses the settings, and all others use no.\n"
            "    With --double-speed yes, the game starts in the 2x speed mode. The music and the movies keep their speed.\n"
            "    --wave then has the sound as the player hears it.\n"
            "    With --resolution 2 to 9, the program draws the battles and these scenes with more pixels: 2 is\n"
            "    two times the width and the height of the PlayStation, and 9 is a picture of 4K. The other parts of\n"
            "    the game do not change. With --smooth-battles yes, the scenes always have 4 or more.\n"
            "    Without this option, --window with --home uses the settings, and all others use 1.\n"
            "    With --graphics vulkan or direct3d12, the graphics card draws all these pictures. With processor,\n"
            "    the processor does it. With automatic, the program selects what this computer has. Without this\n"
            "    option, --window with --home uses the settings, and all others use processor.\n"
            "    With --screen-sync, --window shows the pictures in one of three ways. With vsync, the game follows\n"
            "    the screen, so each picture has its own refresh. mailbox shows the newest picture at each refresh. immediate shows a picture at\n"
            "    once. Without this option, the program uses the settings, and with no settings it uses vsync.\n"
            "    With --render-log, the program writes the time of each of these pictures to FILE, a CSV file. With\n"
            "    --window-log, it does the same for the work of the window. With --render-capture, it writes the\n"
            "    commands of each picture to FILE, for tools/native/gpu_bench. That file has data of your disc.\n"
            "    --render-thread yes draws these pictures on another thread. It is the default, but not with\n"
            "    --input. The pictures are the same with the two.\n"
            "    With --card1 and --card2, the file is the memory card in slot 1 and in slot 2.\n"
            "    The program saves in this file. If there is no such file, the program makes a\n"
            "    new, empty card. The file has 131072 bytes, as in most emulators (.mcd, .mcr).\n"
            "    With --card1, the game does not use the folder saves. Without --card2, slot 2 is\n"
            "    empty. With --data, slot 1 is also empty without --card1. Do not use the file in an\n"
            "    emulator at the same time.\n"
            "    With --input, the controllers and their buttons come only from FILE. With no\n"
            "    --input and no --window, the ports have no controller. native/platform/input_file.h tells the format.\n"
            "    With --frames, the program ends after COUNT frames. An input file can also\n"
            "    end the program. With --picture, it then writes the picture of the screen\n"
            "    to FILE, a BMP file. With --picture-passes, it writes a picture in each of these passes.\n"
            "    PASSES is as for --state-passes, and the pass is at the end of the name of each file.\n"
            "dragon-seeds --home HOME [--game us|jp] --gallery FOLDER [--gallery-motion yes] [--gallery-family DIGIT]\n"
            "    Write a picture of each form of each dragon to FOLDER, and end. The game draws them.\n"
            "    FOLDER must be there. The files are BMP files with 32 bits, and the background is clear.\n"
            "    With --gallery-motion yes, a file has all pictures of the idle animation.\n"
            "    tools/native/gallery.py makes GIF files with this option. DIGIT selects one family:\n"
            "    0, 1, 2, 3, 5, 6, 8 or 9.\n"
            "dragon-seeds --home HOME [--game us|jp] --gallery-view --window\n"
            "    Show the dragons in a window. The buttons select the family, the form and the movement, and they\n"
            "    turn the dragon. Escape closes the window. For a check, give --input or --frames.\n"
            "dragon-seeds --home HOME [--game us|jp] --jukebox --window\n"
            "    Play the music of the game in a window. The buttons select a track and play it. You can give each\n"
            "    track a name. The names are in the file track-names.txt in HOME. Escape closes the window. For a\n"
            "    check, give --input or --frames.\n"
            "dragon-seeds --check-data FOLDER --check-disc us|jp --out OUTPUT\n"
            "    Load the data files in FOLDER, and write the objects of the program to\n"
            "    OUTPUT. nativedata.py check uses this option. The game does not start.\n"
            "dragon-seeds --launcher-steps FILE --home HOME\n"
            "    A check of the launcher, with no window. native/platform/launcher.h tells the format of FILE.\n"
            "dragon-seeds --help\n"
            "    Show this text.\n"
            "\n"
            "You can write an option and its value as one word: --disc=DISC.\n"
            "The game data comes from your disc. The program does not include it.\n");
}

/* The log of the GPU: the port, 0 or 1, and the word. The media file gets the words too. */
static FILE *sGpuLog;

static void LogGpuWord(int port, unsigned int word)
{
    if (sGpuLog != NULL) {
        fprintf(sGpuLog, "%d %08x\n", port, word);
    }
    Media_AddGpuWord(port, word);
}

/* The end of a run with --frames or --input, and the file of --picture. */
static unsigned int sLastFrame;
static const char *sPicturePath;
static PassRange sPictureRange; /* its step is 0 without --picture-passes */

static int sHasWindow;
static int sHasInput;
static int sHasGalleryView;
static int sHasJukebox;

/* Open the graphics card for the fine pictures. If this computer cannot use it, the processor draws them. */
static void StartGraphics(Graphics graphics)
{
    if (graphics == GRAPHICS_PROCESSOR) {
        return;
    }
    if (FineCard_Start(graphics, sHasWindow)) {
        fprintf(stderr, "The graphics card draws the pictures: %s, %s.\n", FineCard_Interface(), FineCard_Name());
        return;
    }
    if (graphics == GRAPHICS_AUTOMATIC) {
        fprintf(stderr, "The processor draws the pictures. This computer has no graphics card with Vulkan or Direct3D 12: %s.\n",
                SDL_GetError());
        return;
    }
    fprintf(stderr, "The program cannot use %s: %s. The processor draws the pictures.\n",
            graphics == GRAPHICS_VULKAN ? "Vulkan" : "Direct3D 12", SDL_GetError());
    Window_SetNote(graphics == GRAPHICS_VULKAN ? "this computer cannot use Vulkan" : "this computer cannot use Direct3D 12");
}

/* PICTURE is null for the picture of the game. */
static void WritePicture(const DisplayPicture *picture, const char *path)
{
    static DisplayPicture game, fine;
    static unsigned int *pixels;

    if (picture == NULL) {
        picture = sHasJukebox ? Jukebox_Picture() : Gallery_Picture();
    }
    if (picture == NULL) {
        Display_ReadWide(&game, Wide_PictureColumns());
        picture = &game;
    }
    if (picture->scale > 1 && picture->card != NULL) { /* the pixels are on the graphics card */
        fine = *picture;
        fine.fine = pixels;
        if (pixels == NULL) {
            Display_MakeFine(&fine, GPU_SCALE_MAX);
            pixels = fine.fine;
        }
        if (!FineCard_Read(picture->card, pixels)) {
            Platform_Stop("The program cannot read the picture of the graphics card.");
        }
        picture = &fine;
    }
    Display_WriteFile(picture, path);
}

/* The name a.bmp gives a-100.bmp in the pass 100. MORE comes after the number. */
static void WriteNamedPicture(const DisplayPicture *picture, unsigned int pass, const char *more)
{
    char path[1024];
    const char *end = strrchr(sPicturePath, '.');

    if (end == NULL || strpbrk(end, "/\\") != NULL) {
        end = sPicturePath + strlen(sPicturePath);
    }
    if (snprintf(path, sizeof(path), "%.*s-%u%s%s", (int)(end - sPicturePath), sPicturePath, pass, more, end) >=
        (int)sizeof(path)) {
        Platform_Stop("The name of the file %s is too long.", sPicturePath);
    }
    WritePicture(picture, path);
}

/* --picture-passes. A picture between this one and the next one is in a-100-between.bmp. An evade has a
   second one, in a-100-between2.bmp. The fine picture of a scene is in a-100-whole.bmp. */
static void WritePassPicture(void)
{
    static unsigned int pass;

    pass++;
    if (sPictureRange.step == 0 || !State_IsInRange(&sPictureRange, pass)) {
        return;
    }
    WriteNamedPicture(NULL, pass, "");
    if (Smooth_WholePicture() != NULL) {
        WriteNamedPicture(Smooth_WholePicture(), pass, "-whole");
    }
    if (Smooth_LastPicture(0) != NULL) {
        WriteNamedPicture(Smooth_LastPicture(0), pass, "-between");
    }
    if (Smooth_LastPicture(1) != NULL) {
        WriteNamedPicture(Smooth_LastPicture(1), pass, "-between2");
    }
}

/* The main loop starts a pass. */
static void NextPass(void)
{
    static unsigned int pass;

    WritePassPicture();
    Window_SetPass(++pass, Overlay_Current());
    SortLog_NextPass();
    /* First, because it can wait (--media-times), and the buttons of this pass must not come sooner. */
    Media_NextPass();
    if (sHasInput) {
        Input_NextPass();
    }
    State_NextPass();
}

static void NextHostFrame(void)
{
    Smooth_NextFrame();
    if (sHasWindow) {
        Window_NextFrame();
    }
    if (!Input_HasEnded() && (sLastFrame == 0 || Clock_StepCount() < sLastFrame)) {
        return;
    }
    State_Close();
    Media_Close();
    SortLog_Close();
    if (sPicturePath != NULL && sPictureRange.step == 0) {
        WritePicture(NULL, sPicturePath);
    }
    exit(0);
}

static void SetLastFrame(const char *text)
{
    char *end;
    unsigned long count = strtoul(text, &end, 10);

    if (*text < '0' || *text > '9' || *end != '\0' || count == 0 || count > 0x7FFFFFFF) {
        fprintf(stderr, "The count of frames %s is not correct.\n", text);
        exit(EXIT_WRONG_OPTIONS);
    }
    sLastFrame = (unsigned int)count;
}

/* --prepare and --check-dump: the game does not start. */
static int PrepareData(const char *disc, const char *home)
{
    Home_StartPrepare();
    Disc_Open(disc);
    SelectGameOfDisc(disc);
    Home_Prepare(home);
    return 0;
}

static int CheckDump(const char *disc)
{
    Disc_Open(disc);
    SelectGameOfDisc(disc);
    Home_CheckDisc();
    printf("The disc is correct: it is the %s disc, %s.\n", Version_IsJp() ? "JP" : "US", Version_Get()->sha1);
    return 0;
}

static FILE *OpenLog(const char *path)
{
    FILE *file = fopen(path, "w");

    if (file == NULL) {
        Platform_Stop("The program cannot write the file %s.", path);
    }
    return file;
}

int main(int argc, char **argv)
{
    const char *ratio = NULL;
    const char *data = NULL, *check = NULL, *checkDisc = NULL, *out = NULL, *soundLog = NULL, *disc = NULL, *gpuLog = NULL;
    const char *wave = NULL, *state = NULL, *statePasses = NULL, *media = NULL;
    const char *picturePasses = NULL;
    const char *mediaPasses = NULL, *mediaTimes = NULL, *mediaLate = NULL;
    const char *frames = NULL, *input = NULL, *cards[CARD_SLOTS] = { NULL };
    const char *home = NULL, *dump = NULL, *steps = NULL, *game = NULL, *rules = NULL, *smooth = NULL, *thread = NULL, *resolution = NULL, *graphicsName = NULL, *syncName = NULL;
    Graphics graphics = GRAPHICS_PROCESSOR;
    const char *renderLog = NULL, *sortLog = NULL, *windowLog = NULL, *capture = NULL;
    int scale = 1, hasBetween = 0;
    const char *speed = NULL;
    const char *gallery = NULL, *motion = NULL, *family = NULL;
    static Settings settings;
    int i, prepare = 0, given = 0;

    Platform_CheckHost();
    for (i = 1; i < argc; i++) {
        /* "--disc=FILE" is the same as "--disc FILE". A launcher needs the first form. */
        char *equal = strncmp(argv[i], "--", 2) == 0 ? strchr(argv[i], '=') : NULL;
        const char **value;

        if (equal != NULL) {
            *equal = '\0';
        }
        value = strcmp(argv[i], "--data") == 0                      ? &data
                             : strcmp(argv[i], "--home") == 0       ? &home
                             : strcmp(argv[i], "--check-dump") == 0 ? &dump
                             : strcmp(argv[i], "--launcher-steps") == 0 ? &steps
                             : strcmp(argv[i], "--check-data") == 0 ? &check
                             : strcmp(argv[i], "--check-disc") == 0 ? &checkDisc
                             : strcmp(argv[i], "--out") == 0        ? &out
                             : strcmp(argv[i], "--sound-log") == 0  ? &soundLog
                             : strcmp(argv[i], "--gpu-log") == 0    ? &gpuLog
                             : strcmp(argv[i], "--sort-log") == 0   ? &sortLog
                             : strcmp(argv[i], "--wave") == 0       ? &wave
                             : strcmp(argv[i], "--state") == 0      ? &state
                             : strcmp(argv[i], "--state-passes") == 0 ? &statePasses
                             : strcmp(argv[i], "--media") == 0      ? &media
                             : strcmp(argv[i], "--media-passes") == 0 ? &mediaPasses
                             : strcmp(argv[i], "--media-times") == 0 ? &mediaTimes
                             : strcmp(argv[i], "--media-late") == 0 ? &mediaLate
                             : strcmp(argv[i], "--disc") == 0       ? &disc
                             : strcmp(argv[i], "--game") == 0       ? &game
                             : strcmp(argv[i], "--rules") == 0      ? &rules
                             : strcmp(argv[i], "--ratio") == 0      ? &ratio
                             : strcmp(argv[i], "--smooth-battles") == 0 ? &smooth
                             : strcmp(argv[i], "--double-speed") == 0 ? &speed
                             : strcmp(argv[i], "--resolution") == 0 ? &resolution
                             : strcmp(argv[i], "--graphics") == 0   ? &graphicsName
                             : strcmp(argv[i], "--screen-sync") == 0 ? &syncName
                             : strcmp(argv[i], "--render-log") == 0 ? &renderLog
                             : strcmp(argv[i], "--render-capture") == 0 ? &capture
                             : strcmp(argv[i], "--window-log") == 0 ? &windowLog
                             : strcmp(argv[i], "--render-thread") == 0 ? &thread
                             : strcmp(argv[i], "--frames") == 0     ? &frames
                             : strcmp(argv[i], "--gallery") == 0    ? &gallery
                             : strcmp(argv[i], "--gallery-motion") == 0 ? &motion
                             : strcmp(argv[i], "--gallery-family") == 0 ? &family
                             : strcmp(argv[i], "--input") == 0      ? &input
                             : strcmp(argv[i], "--picture") == 0    ? &sPicturePath
                             : strcmp(argv[i], "--picture-passes") == 0 ? &picturePasses
                             : strcmp(argv[i], "--card1") == 0      ? &cards[0]
                             : strcmp(argv[i], "--card2") == 0      ? &cards[1]
                                                                    : NULL;

        if (equal == NULL && strcmp(argv[i], "--help") == 0) {
            PrintHelp(stdout);
            return 0;
        }
        if (equal == NULL && strcmp(argv[i], "--window") == 0) {
            sHasWindow = 1;
            continue;
        }
        if (equal == NULL && strcmp(argv[i], "--gallery-view") == 0) {
            sHasGalleryView = 1;
            continue;
        }
        if (equal == NULL && strcmp(argv[i], "--jukebox") == 0) {
            sHasJukebox = 1;
            continue;
        }
        if (equal == NULL && strcmp(argv[i], "--prepare") == 0) {
            prepare = 1;
            continue;
        }
        if (value == NULL || (equal == NULL && i + 1 == argc) || (equal != NULL && equal[1] == '\0') || *value != NULL) {
            fprintf(stderr, "The option %s is not correct.\n\n", argv[i]);
            PrintHelp(stderr);
            return EXIT_WRONG_OPTIONS;
        }
        *value = equal != NULL ? equal + 1 : argv[++i];
        given++;
    }
    if (sHasGalleryView && (gallery != NULL || dump != NULL || prepare || steps != NULL || check != NULL ||
                            (!sHasWindow && input == NULL && frames == NULL))) {
        fputs("Use --gallery-view with --window, --input or --frames.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (sHasJukebox && (sHasGalleryView || gallery != NULL || dump != NULL || prepare || steps != NULL || check != NULL ||
                        data != NULL || (!sHasWindow && input == NULL && frames == NULL))) {
        fputs("Use --jukebox with --home, and with --window, --input or --frames.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (dump != NULL) {
        if (given != 1 || prepare || sHasWindow) {
            fputs("Use --check-dump with no other option.\n\n", stderr);
            PrintHelp(stderr);
            return EXIT_WRONG_OPTIONS;
        }
        return CheckDump(dump);
    }
    if (prepare) {
        if (disc == NULL || given != (home != NULL) + 1 || sHasWindow) {
            fputs("Use --prepare with --disc and --home, and with no other option.\n\n", stderr);
            PrintHelp(stderr);
            return EXIT_WRONG_OPTIONS;
        }
        if (home == NULL && (home = Home_Default()) == NULL) {
            fputs("The program has no folder for the game data. Give it with --home.\n\n", stderr);
            PrintHelp(stderr);
            return EXIT_WRONG_OPTIONS;
        }
        return PrepareData(disc, home);
    }
    if (steps != NULL && (home == NULL || given != 2 || sHasWindow)) {
        fputs("Use --launcher-steps with --home, and with no other option.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (given == (home != NULL) + (steps != NULL) && !sHasWindow) {
        if (home == NULL && (home = Home_Default()) == NULL) {
            fputs("The program has no folder for the game data. Give it with --home.\n\n", stderr);
            PrintHelp(stderr);
            return EXIT_WRONG_OPTIONS;
        }
        return Launcher_Run(home, steps);
    }
    if (gallery == NULL && (motion != NULL || family != NULL)) {
        fputs("Use --gallery-motion and --gallery-family with --gallery.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (motion != NULL && strcmp(motion, "yes") != 0 && strcmp(motion, "no") != 0) {
        fprintf(stderr, "The value %s of --gallery-motion is not correct. Give yes or no.\n", motion);
        return EXIT_WRONG_OPTIONS;
    }
    if (!Gallery_SelectFamily(family)) {
        fprintf(stderr, "The family %s is not correct. Give 0, 1, 2, 3, 5, 6, 8 or 9.\n", family);
        return EXIT_WRONG_OPTIONS;
    }
    if (gallery != NULL && (given != 1 + (home != NULL) + (game != NULL) + (motion != NULL) + (family != NULL) ||
                            sHasWindow)) {
        fputs("Use --gallery with --home and --game, and with no other option.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (home != NULL && (data != NULL || check != NULL)) {
        fputs("Use --home without --data and --check-data.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (game != NULL && (disc != NULL || data != NULL || check != NULL)) {
        fputs("Use --game without --disc, --data and --check-data.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (home == NULL && data == NULL && check == NULL) {
        home = Home_Default();
    }
    if ((check != NULL) != (out != NULL) || (check != NULL) != (checkDisc != NULL) || (check != NULL && data != NULL)) {
        fputs("Use --check-data, --check-disc and --out together, and without --data.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if ((soundLog != NULL || gpuLog != NULL || wave != NULL || disc != NULL || frames != NULL || input != NULL ||
         cards[0] != NULL || cards[1] != NULL || state != NULL || media != NULL || rules != NULL || ratio != NULL ||
         smooth != NULL || speed != NULL || resolution != NULL || graphicsName != NULL || syncName != NULL || sHasWindow) &&
        data == NULL && home == NULL) {
        fputs("Use --sound-log, --gpu-log, --wave, --window, --input, --frames, --card1, --card2, --state, --media,\n"
              "--rules, --ratio, --smooth-battles, --double-speed, --resolution, --graphics, --screen-sync and --disc with --home or --data.\n\n",
              stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (sPicturePath != NULL && frames == NULL && input == NULL) {
        fputs("Use --picture with --frames or --input.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (picturePasses != NULL && sPicturePath == NULL) {
        fputs("Use --picture-passes with --picture.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (picturePasses != NULL && !State_ReadRange(picturePasses, &sPictureRange)) {
        fprintf(stderr, "The passes %s are not correct. Give FIRST-LAST/STEP, for example 100-900/10.\n", picturePasses);
        return EXIT_WRONG_OPTIONS;
    }
    if (statePasses != NULL && state == NULL) {
        fputs("Use --state-passes with --state.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (mediaLate != NULL && mediaTimes == NULL) {
        fputs("Use --media-late with --media-times.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if ((mediaPasses != NULL || mediaTimes != NULL) && media == NULL) {
        fputs("Use --media-passes and --media-times with --media.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (sortLog != NULL && data == NULL && home == NULL) {
        fputs("Use --sort-log with --data or --home.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (check != NULL) {
        if (!SelectGame(checkDisc)) {
            fprintf(stderr, "The disc %s is not correct. Give us or jp.\n", checkDisc);
            return EXIT_WRONG_OPTIONS;
        }
        Data_Check(check, out);
        return 0;
    }
    if (data == NULL && home == NULL) {
        fputs("The program has no game data. Give your home folder with --home.\n\n", stderr);
        PrintHelp(stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (home != NULL && (disc == NULL || sHasWindow)) {
        Settings_Load(&settings, home);
        if (sHasJukebox) { /* it looks as the launcher, which has no filter */
            settings.filter = FILTER_SHARP;
            settings.whole_multiples = 0;
        }
        Window_UseSettings(&settings);
        /* The passes of an input file are those of the retail game. */
        if (input == NULL) {
            Rules_Select(settings.rules);
        }
        /* Only a player gets the wide picture of the settings. A compare must ask for it. */
        if (input == NULL && sHasWindow && !sHasGalleryView && !sHasJukebox) {
            Wide_Select(settings.ratio);
        }
    }
    if (rules != NULL && !Rules_SelectText(rules)) {
        fprintf(stderr, "The rules %s are not correct. Give original, recommended, or names of include/rules.h.\n", rules);
        return EXIT_WRONG_OPTIONS;
    }
    if (ratio != NULL) {
        if (Wide_FromName(ratio) < 0) {
            fprintf(stderr, "The ratio %s is not correct. Give 4:3, 16:10, 16:9 or 21:9.\n", ratio);
            return EXIT_WRONG_OPTIONS;
        }
        Wide_Select(Wide_FromName(ratio));
    }
    if (smooth != NULL && strcmp(smooth, "yes") != 0 && strcmp(smooth, "no") != 0) {
        fprintf(stderr, "The value %s of --smooth-battles is not correct. Give yes or no.\n", smooth);
        return EXIT_WRONG_OPTIONS;
    }
    if (speed != NULL && strcmp(speed, "yes") != 0 && strcmp(speed, "no") != 0) {
        fprintf(stderr, "The value %s of --double-speed is not correct. Give yes or no.\n", speed);
        return EXIT_WRONG_OPTIONS;
    }
    if (speed != NULL && (sHasJukebox || sHasGalleryView)) {
        fputs("Use --double-speed without --jukebox and --gallery-view.\n", stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (thread != NULL && strcmp(thread, "yes") != 0 && strcmp(thread, "no") != 0) {
        fprintf(stderr, "The value %s of --render-thread is not correct. Give yes or no.\n", thread);
        return EXIT_WRONG_OPTIONS;
    }
    if (resolution != NULL && Settings_ResolutionFromName(resolution) == 0) {
        fprintf(stderr, "The resolution %s is not correct. Give a number from 1 to %d.\n", resolution, GPU_SCALE_MAX);
        return EXIT_WRONG_OPTIONS;
    }
    if (graphicsName != NULL && Settings_GraphicsFromName(graphicsName) < 0) {
        fprintf(stderr, "The value %s of --graphics is not correct. Give automatic, processor, vulkan or direct3d12.\n",
                graphicsName);
        return EXIT_WRONG_OPTIONS;
    }
    if (syncName != NULL) {
        if (Settings_SyncFromName(syncName) < 0 || !sHasWindow) {
            fputs("Use --screen-sync with --window. Give vsync, mailbox or immediate.\n", stderr);
            return EXIT_WRONG_OPTIONS;
        }
        Window_UseSync((ScreenSync)Settings_SyncFromName(syncName));
    }
    /* A compare must ask for these, as for the wide picture. */
    if (sHasWindow && input == NULL && !sHasGalleryView && !sHasJukebox && home != NULL) {
        hasBetween = settings.smooth_battles;
        scale = settings.resolution;
        graphics = settings.graphics;
    }
    hasBetween = smooth != NULL ? strcmp(smooth, "yes") == 0 : hasBetween;
    graphics = graphicsName != NULL ? (Graphics)Settings_GraphicsFromName(graphicsName) : graphics;
    scale = resolution != NULL ? Settings_ResolutionFromName(resolution) : scale;
    if ((renderLog != NULL || capture != NULL) && !hasBetween && scale == 1) {
        fputs("Use --render-log and --render-capture with --resolution or --smooth-battles yes.\n", stderr);
        return EXIT_WRONG_OPTIONS;
    }
    if (sortLog != NULL) {
        SortLog_Start(sortLog);
    }
    if (hasBetween || scale > 1) {
        if (renderLog != NULL) {
            Jobs_SetLog(renderLog);
        }
        if (capture != NULL) {
            Renderer_SetCapture(capture);
        }
        StartGraphics(graphics);
        /* The pictures are the same with the thread and without it. But a picture that is late does not show,
           so a run with an input file has no thread. A test can ask for it. */
        Smooth_Start(thread != NULL ? strcmp(thread, "yes") == 0 : input == NULL, hasBetween, scale, FineCard_Drawer());
        Window_SetPictureFunction(Smooth_Picture);
    }
    /* First, because the state file and the media file have the name of the disc. */
    if (disc != NULL) {
        Disc_Open(disc);
        SelectGameOfDisc(disc);
        if (data == NULL) {
            data = Home_DataFolder(home);
        }
    } else {
        if (home != NULL && game == NULL) {
            game = Home_LastDisc(home);
        }
        if (game == NULL && (settings.game != SETTINGS_NONE || settings.old_disc[0] != 0)) {
            fputs("The game data is not ready. Run the program one time with --prepare.\n", stderr);
            return HOME_EXIT_NOT_READY;
        }
        if (game == NULL) {
            fputs("The program has no disc. Select it in the launcher, or give its .cue file with --disc.\n\n", stderr);
            PrintHelp(stderr);
            return EXIT_WRONG_OPTIONS;
        }
        if (!SelectGame(game)) {
            fprintf(stderr, "The game %s is not correct. Give us or jp.\n", game);
            return EXIT_WRONG_OPTIONS;
        }
        data = Home_DataFolder(home);
        Home_OpenFiles(home);
    }
    if (soundLog != NULL) {
        Sound_SetLog(OpenLog(soundLog));
    }
    if (wave != NULL) {
        Sound_OpenWave(wave);
    }
    if (gpuLog != NULL) {
        sGpuLog = OpenLog(gpuLog);
    }
    if (gpuLog != NULL || media != NULL) {
        Gpu_SetListener(LogGpuWord);
    }
    if (frames != NULL) {
        SetLastFrame(frames);
    }
    if (input != NULL) {
        Input_Open(input);
        sHasInput = 1;
    }
    if (state != NULL && !State_Open(state, statePasses)) {
        fprintf(stderr, "The passes %s are not correct. Give FIRST-LAST/STEP, for example 100-900/10.\n", statePasses);
        return EXIT_WRONG_OPTIONS;
    }
    if (media != NULL && !Media_Open(media, mediaPasses)) {
        fprintf(stderr, "The passes %s are not correct. Give FIRST-LAST/STEP, for example 100-900/10.\n", mediaPasses);
        return EXIT_WRONG_OPTIONS;
    }
    if (mediaTimes != NULL && !Media_FollowTimes(mediaTimes, mediaLate)) {
        fprintf(stderr, "The count %s of --media-late is not correct. Give a number from 1 to 100.\n", mediaLate);
        return EXIT_WRONG_OPTIONS;
    }
    if (input != NULL || state != NULL || media != NULL || windowLog != NULL) {
        Pad_SetPassFunction(NextPass);
    }
    if (frames != NULL || input != NULL || sHasWindow) {
        Clock_SetHostFrame(NextHostFrame);
    }
    Clock_SetDouble(speed != NULL && strcmp(speed, "yes") == 0);
    if (sHasWindow) {
        if (windowLog != NULL) {
            Window_SetLog(windowLog);
        }
        Window_UseSides(Wide_PictureColumns());
        if (!sHasJukebox && !sHasGalleryView) { /* the jukebox shows the time of the music from the frame clock */
            Window_UseSpeedKey();
        }
        Window_Open(input == NULL);
    }
    for (i = 0; i < CARD_SLOTS; i++) {
        if (cards[i] != NULL) {
            CardFile_Insert(i, cards[i]);
        }
    }
    /* The gallery and the jukebox have no saves, and many runs of them can use one home folder at the same time. */
    if (home != NULL && cards[0] == NULL && gallery == NULL && !sHasGalleryView && !sHasJukebox) {
        CardFile_InsertFolder(0, Home_SavesFolder(home));
    }
    Data_Open(data);
    Data_FillImage("exe");
    Overlay_Start();
    if (sHasGalleryView) {
        Gallery_StartView(sGallery);
    }
    if (sHasJukebox) {
        Jukebox_StartView(sJukebox, sGallery, home);
    }
    if (gallery != NULL) {
        Gallery_Start(sGallery, gallery, motion != NULL && strcmp(motion, "yes") == 0);
    }
    sStart();
    Platform_Stop("The main function of the game returned. This is an error.");
}
