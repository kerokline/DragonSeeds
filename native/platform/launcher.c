/* The launcher (launcher.h). The texts are for the player (CLAUDE.md, rule 8). */
#include "launcher.h"

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <errno.h>
#include <unistd.h>
#endif

#include <SDL3/SDL.h>

#include "disc_version.h"
#include "gpu.h"
#include "home.h"
#include "platform.h"
#include "rule_select.h"
#include "settings.h"
#include "ui.h"
#include "wide_select.h"

#define TITLE "Dragon Seeds"
#define STOPPED "Dragon Seeds stopped. " /* the start of each message of Platform_Stop */
#define GAME_CHECK_FRAMES "120"

#define TEXT_ROOM 2048
#define MOST_ARGUMENTS 10
#define WAIT_LIMIT_MILLISECONDS 120000

#define MARGIN 12
#define PAGE_WIDTH (UI_WIDTH - 2 * MARGIN)

typedef enum { PAGE_TITLE, PAGE_DISPLAY, PAGE_CRT, PAGE_CONTROLS, PAGE_RULES, PAGE_EXTRAS, PAGE_DATA, PAGE_CAPTURE, PAGE_PREPARE, PAGE_MESSAGE } Page;

static const char *sHome;
static Settings sSettings;
static Page sPage;
static int sGame; /* the game to play: its place in gDiscVersions, or SETTINGS_NONE */
static int sIsThere[DISC_VERSION_COUNT]; /* the games that the player prepared */
static int sEnd; /* the player leaves, or the game ended */

static char sNote[TEXT_ROOM]; /* a result, on the title page and on the disc page */
static char sMessageTitle[64], sMessage[TEXT_ROOM];
static int sMessageHasDisc; /* the message page has a button for another disc */
static Page sMessageBack;

/* The button of the PS1 that gets a new key or a new controller button. */
static int sBindButton, sBindIsPad;
static Page sBindBack;
static char sBindNote[128];

/* The program that the launcher started. */
static SDL_Process *sChild;
static SDL_IOStream *sChildText;
static int sChildIsGame;
static int sChildStarted; /* since the last step "wait" of the test */
static char sLine[TEXT_ROOM], sChildMessage[TEXT_ROOM], sChildWork[128];
static size_t sLineLength;
static double sChildPart;

/* The disc that the preparation checks. The settings get it only if it is correct. */
static char sNewDisc[SETTINGS_PATH_ROOM];
static int sPlayAfter;
/* What the player started. All are the same program with the same game data. */
typedef enum { STARTS_GAME, STARTS_GALLERY, STARTS_JUKEBOX } Start;
static Start sStart;
static const struct {
    const char *button; /* the name of its button on the title page */
    const char *option;
    const char *title, *name; /* for a stop */
} sStarts[] = {
    { "Play", NULL, "The game stopped", "game" },
    { "Gallery", "--gallery-view", "The gallery stopped", "gallery" },
    { "Jukebox", "--jukebox", "The jukebox stopped", "jukebox" },
};
static int sKeepsGame; /* a check of a disc in the list does not change the game to play */
static int sIsMissing[DISC_VERSION_COUNT]; /* the disc file was not there when the page Data opened */
static Page sPrepareBack;

static FILE *sSteps;
static int sStepNumber;

static void Set(char *to, size_t room, const char *format, ...) PLATFORM_FORMAT(3, 4);

/* A longer text loses its end. */
static void Set(char *to, size_t room, const char *format, ...)
{
    va_list args;

    va_start(args, format);
    vsnprintf(to, room, format, args);
    va_end(args);
}

/* Each change goes to the file immediately, so no way to leave the launcher loses it. */
static void Save(void)
{
    Home_MakeFolder(sHome);
    Settings_Save(&sSettings, sHome);
}

/* In the order of gDiscVersions. */
static const char *const sDiscNames[DISC_VERSION_COUNT] = { "US disc", "Japanese disc" };

/*
 * The languages that the player can select. DISC is the game that has the language. Now each disc has one
 * language, so the settings keep only the game. A second language of a disc also needs a key in the settings.
 */
static const struct {
    const char *label;
    int disc;
} sLanguages[] = { { "English (US)", 0 }, { "Japanese (JP)", 1 } };

#define LANGUAGE_COUNT ((int)(sizeof sLanguages / sizeof sLanguages[0]))

/* Find the games that are there, and the one to play. The settings have a disc file only after its
   preparation. So a game with a disc file is there, also if a later preparation stopped in the middle. */
static void FindGames(void)
{
    const char *name = Home_LastDisc(sHome);
    int i, last = name != NULL ? Version_Find(name) : SETTINGS_NONE;

    /* An older version kept only the file of the last disc that it prepared. */
    if (last != SETTINGS_NONE && sSettings.old_disc[0] != 0) {
        if (sSettings.discs[last][0] == 0) {
            Set(sSettings.discs[last], sizeof sSettings.discs[last], "%s", sSettings.old_disc);
        }
        sSettings.old_disc[0] = 0;
    }
    for (i = 0; i < DISC_VERSION_COUNT; i++) {
        sIsThere[i] = sSettings.discs[i][0] != 0 || Home_WasPrepared(sHome, gDiscVersions[i].name);
    }
    sGame = sSettings.game;
    if (sGame == SETTINGS_NONE || !sIsThere[sGame]) {
        sGame = last;
    }
    for (i = 0; i < DISC_VERSION_COUNT && (sGame == SETTINGS_NONE || !sIsThere[sGame]); i++) {
        sGame = sIsThere[i] ? i : SETTINGS_NONE;
    }
}

/* The disc file of the game to play. It is empty if the program does not know it. */
static const char *GameDisc(void)
{
    return sGame != SETTINGS_NONE ? sSettings.discs[sGame] : sSettings.old_disc;
}

static void ShowStop(const char *message)
{
    Ui_ErrorDialog("Dragon Seeds stopped", message);
}

/* Only when the page opens: a drive can be slow. */
static void FindDiscFiles(void)
{
    int i;

    for (i = 0; i < DISC_VERSION_COUNT; i++) {
        SDL_PathInfo info;

        sIsMissing[i] = sSettings.discs[i][0] != 0 &&
                        !(SDL_GetPathInfo(sSettings.discs[i], &info) && info.type == SDL_PATHTYPE_FILE);
    }
}

static void Open(Page page, const char *widget)
{
    if (page == PAGE_DATA) {
        FindDiscFiles();
    }
    sPage = page;
    Ui_NewPage(widget);
}

static void ShowMessage(const char *title, const char *message, int hasDisc, Page back)
{
    Set(sMessageTitle, sizeof sMessageTitle, "%s", title);
    Set(sMessage, sizeof sMessage, "%s", message);
    sMessageHasDisc = hasDisc;
    sMessageBack = back;
    Open(PAGE_MESSAGE, NULL);
}

static const char *FileName(const char *path)
{
    const char *name = path;

    for (; *path != 0; path++) {
        if (*path == '/' || *path == '\\') {
            name = path + 1;
        }
    }
    return name;
}

/* ------------------------------------------- the programs that it starts */

/* The path of this program. */
static const char *OwnPath(void)
{
    static char path[SETTINGS_PATH_ROOM];
#ifdef _WIN32
    /* The code page is UTF-8 (windows_utf8.rc). */
    DWORD length = GetModuleFileNameA(NULL, path, sizeof path);

    if (length == 0 || length >= sizeof path) {
        Platform_Stop("The program cannot find its own file: error %lu.", GetLastError());
    }
#else
    ssize_t length = readlink("/proc/self/exe", path, sizeof path);

    if (length < 0 || (size_t)length >= sizeof path) {
        Platform_Stop("The program cannot find its own file: %s.", strerror(errno));
    }
    path[length] = 0;
#endif
    return path;
}

/* ARGUMENTS ends with a null. The launcher reads the standard output of the preparation, and the
   error output of the game. */
static void StartChild(const char *const *arguments, int isGame)
{
    SDL_PropertiesID options = SDL_CreateProperties();

    /* SDL gives no exit code for a "background" process, so this is a usual one. */
    SDL_SetPointerProperty(options, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, (void *)arguments);
    SDL_SetNumberProperty(options, SDL_PROP_PROCESS_CREATE_STDIN_NUMBER, SDL_PROCESS_STDIO_NULL);
    SDL_SetNumberProperty(options, SDL_PROP_PROCESS_CREATE_STDOUT_NUMBER,
                          isGame ? SDL_PROCESS_STDIO_NULL : SDL_PROCESS_STDIO_APP);
    SDL_SetNumberProperty(options, SDL_PROP_PROCESS_CREATE_STDERR_NUMBER,
                          isGame ? SDL_PROCESS_STDIO_APP : SDL_PROCESS_STDIO_NULL);
    sChild = SDL_CreateProcessWithProperties(options);
    SDL_DestroyProperties(options);
    if (sChild == NULL) {
        Platform_Stop("The launcher cannot start the program again: %s.", SDL_GetError());
    }
    sChildText = SDL_GetPointerProperty(SDL_GetProcessProperties(sChild),
                                        isGame ? SDL_PROP_PROCESS_STDERR_POINTER : SDL_PROP_PROCESS_STDOUT_POINTER, NULL);
    if (sChildText == NULL) {
        Platform_Stop("The launcher cannot read the messages of the program that it started.");
    }
    sChildIsGame = isGame;
    sChildStarted = 1;
    sChildMessage[0] = 0;
    sChildPart = 0;
    sLineLength = 0;
    Set(sChildWork, sizeof sChildWork, "Checking your disc");
}

static void ChildLine(const char *line)
{
    double part;
    int at = 0;

    if (sChildIsGame) {
        size_t length = strlen(sChildMessage);

        fprintf(stderr, "%s\n", line);
        if (strncmp(line, STOPPED, strlen(STOPPED)) == 0) {
            Set(sChildMessage, sizeof sChildMessage, "%s", line + strlen(STOPPED));
        } else if (length > 0) { /* the next line of the same message */
            Set(sChildMessage + length, sizeof sChildMessage - length, "\n%s", line);
        }
    } else if (sscanf(line, "progress %lf %n", &part, &at) == 1 && at > 0) {
        sChildPart = part;
        Set(sChildWork, sizeof sChildWork, "%s", line + at);
    } else { /* the cause of the stop (home.c) */
        static const char wrong[] = "wrong-input game ";

        Set(sChildMessage, sizeof sChildMessage, "%s",
            strncmp(line, wrong, strlen(wrong)) == 0 ? line + strlen(wrong) : line);
    }
}

static void ReadChild(void)
{
    char text[512];
    size_t i, count;

    while ((count = SDL_ReadIO(sChildText, text, sizeof text)) > 0) {
        for (i = 0; i < count; i++) {
            if (text[i] == '\n' || sLineLength == sizeof sLine - 1) {
                sLine[sLineLength] = 0;
                sLineLength = 0;
                ChildLine(sLine);
            }
            if (text[i] != '\n' && text[i] != '\r') {
                sLine[sLineLength++] = text[i];
            }
        }
    }
}

/* 1 when the program ended. CODE gets its exit code. */
static int ChildHasEnded(int *code)
{
    ReadChild();
    if (!SDL_WaitProcess(sChild, false, code)) {
        return 0;
    }
    ReadChild(); /* what it wrote before its end */
    if (sLineLength > 0) {
        sLine[sLineLength] = 0;
        sLineLength = 0;
        ChildLine(sLine);
    }
    SDL_DestroyProcess(sChild);
    sChild = NULL;
    return 1;
}

static void StopChild(void)
{
    int code;

    if (sChild != NULL) {
        SDL_KillProcess(sChild, true);
        SDL_WaitProcess(sChild, true, &code);
        SDL_DestroyProcess(sChild);
        sChild = NULL;
    }
}

/* A preparation that stops in the middle is not ready, so the next one starts again (home.c). */
static void StartPrepare(const char *disc, int playAfter, Page back)
{
    const char *arguments[MOST_ARGUMENTS] = { OwnPath(), "--prepare", "--disc", disc, "--home", sHome, NULL };

    if (disc != sNewDisc) {
        Set(sNewDisc, sizeof sNewDisc, "%s", disc);
    }
    sPlayAfter = playAfter;
    sKeepsGame = 0;
    sPrepareBack = back;
    sNote[0] = 0;
    StartChild(arguments, 0);
    Open(PAGE_PREPARE, NULL);
}

/* The game, the gallery or the jukebox (sStart). */
static void StartGame(void)
{
    const char *game = gDiscVersions[sGame].name;
    const char *window[MOST_ARGUMENTS] = { OwnPath(), "--home", sHome, "--game", game, "--window",
                                           sStarts[sStart].option, NULL };
    const char *check[MOST_ARGUMENTS] = { OwnPath(), "--home", sHome, "--game", game, "--frames", GAME_CHECK_FRAMES,
                                          sStarts[sStart].option, NULL };

    sNote[0] = 0;
    StartChild(sSteps != NULL ? check : window, 1);
    Ui_Show(0);
}

static void PrepareEnded(int code)
{
    const char *name;
    int i, game, play;

    if (code != 0) {
        ShowMessage(code == HOME_EXIT_WRONG_DISC ? "You cannot use this disc file" : "The game data is not ready",
                    sChildMessage[0] != 0 ? sChildMessage : "The preparation stopped, and it gave no cause.", 1,
                    sPrepareBack);
        return;
    }
    name = Home_LastDisc(sHome); /* the preparation wrote which game it is */
    if (name == NULL) {
        Platform_Stop("The preparation did not tell the game of the disc. This is an error of the program.");
    }
    game = Version_Find(name);
    play = sKeepsGame && sGame != SETTINGS_NONE ? sGame : game;
    if (sSettings.game != play || strcmp(sSettings.discs[game], sNewDisc) != 0) {
        for (i = 0; i < DISC_VERSION_COUNT; i++) { /* the file can have another disc now */
            if (strcmp(sSettings.discs[i], sNewDisc) == 0) {
                sSettings.discs[i][0] = 0;
            }
        }
        Set(sSettings.discs[game], sizeof sSettings.discs[game], "%s", sNewDisc);
        sSettings.old_disc[0] = 0;
        sSettings.game = play;
        Save();
    }
    FindGames();
    Set(sNote, sizeof sNote, "Your disc is correct. The game data is ready.");
    Open(sPrepareBack, sPrepareBack == PAGE_TITLE ? "Play" : NULL);
    if (sPlayAfter) {
        StartGame();
    }
}

static void GameEnded(int code)
{
    if (code == 0 && sStart == STARTS_GAME) {
        sEnd = 1;
        return;
    }
    Ui_Show(1);
    if (code == 0) {
        Open(PAGE_TITLE, sStarts[sStart].button);
        return;
    }
    if (code == HOME_EXIT_NOT_READY && !sPlayAfter) {
        /* A new version of the program, or another disc: make the data, and start again one time. */
        if (GameDisc()[0] != 0) {
            StartPrepare(GameDisc(), 1, PAGE_TITLE);
        } else {
            Set(sChildMessage, sizeof sChildMessage,
                "The program must make the game data again, and it does not know your disc file. Select the .cue file "
                "of this disc: %s.", sDiscNames[sGame]);
            ShowMessage("The game data is not ready", sChildMessage, 1, PAGE_TITLE);
        }
        return;
    }
    if (sChildMessage[0] == 0) {
        Set(sChildMessage, sizeof sChildMessage,
            "The %s ended with an error, and it gave no cause. The exit code is 0x%X.", sStarts[sStart].name,
            (unsigned int)code);
    }
    ShowMessage(sStarts[sStart].title, sChildMessage, 0, PAGE_TITLE);
}

/* --------------------------------------------------------------- the pages */

static void PickedDisc(void)
{
    char path[SETTINGS_PATH_ROOM], error[256];

    /* On some hosts the player can use the window while the dialog is open. The answer then waits
       for the end of the work, or of the capture. */
    if (sChild != NULL || sPage == PAGE_CAPTURE || !Ui_Picked(path, sizeof path, error, sizeof error)) {
        return;
    }
    if (error[0] != 0) {
        ShowMessage("You cannot select a file", error, 0, sPage == PAGE_MESSAGE ? sMessageBack : sPage);
    } else if (path[0] != 0) {
        StartPrepare(path, 0, sPage == PAGE_MESSAGE ? sMessageBack : sPage);
    }
}

static UiColor Mix(UiColor from, UiColor to, float part)
{
    UiColor color;

    color.r = (unsigned char)((float)from.r + ((float)to.r - (float)from.r) * part);
    color.g = (unsigned char)((float)from.g + ((float)to.g - (float)from.g) * part);
    color.b = (unsigned char)((float)from.b + ((float)to.b - (float)from.b) * part);
    return color;
}

/* Our own picture, from numbers only: the evening, some stars, the moon and three rows of hills. */
static void DrawScene(void)
{
    static const UiColor top = { 14, 16, 42 }, middle = { 84, 48, 92 }, low = { 226, 122, 84 };
    static const UiColor star = { 214, 214, 236 }, moon = { 250, 232, 190 };
    static const struct {
        UiColor color;
        float base, high, wave, start;
    } hills[] = {
        { { 92, 50, 82 }, 158, 15, 0.031f, 0.6f },
        { { 52, 32, 64 }, 184, 13, 0.043f, 2.4f },
        { { 22, 18, 38 }, 212, 9, 0.027f, 4.1f },
    };
    unsigned int number = 7;
    size_t row;
    int x, y, i;

    for (y = 0; y < UI_HEIGHT; y += 4) {
        float part = (float)y / 170;

        Ui_Fill(0, y, UI_WIDTH, 4, part < 0.6f ? Mix(top, middle, part / 0.6f)
                                               : Mix(middle, low, part < 1 ? (part - 0.6f) / 0.4f : 1));
    }
    for (i = 0; i < 60; i++) {
        number = number * 1103515245u + 12345u;
        x = (int)(number >> 16) % UI_WIDTH;
        number = number * 1103515245u + 12345u;
        y = (int)(number >> 16) % 100;
        Ui_Fill(x, y, 1, 1, Mix(star, middle, (float)y / 110));
    }
    for (y = -13; y <= 13; y++) {
        int half = (int)sqrtf((float)(13 * 13 + 6 - y * y));

        Ui_Fill(262 - half, 104 + y, 2 * half + 1, 1, moon);
    }
    for (row = 0; row < sizeof hills / sizeof hills[0]; row++) {
        for (x = 0; x < UI_WIDTH; x += 2) {
            float at = (float)x * hills[row].wave + hills[row].start;

            y = (int)(hills[row].base + hills[row].high * (sinf(at) + 0.4f * sinf(at * 2.7f)));
            Ui_Fill(x, y, 2, UI_HEIGHT - y, hills[row].color);
        }
    }
}

static void DrawPaper(void)
{
    static const UiColor paper = { 20, 24, 40 };

    Ui_Fill(0, 0, UI_WIDTH, UI_HEIGHT, paper);
}

static int LanguagesThere(void)
{
    int i, count = 0;

    for (i = 0; i < LANGUAGE_COUNT; i++) {
        count += sIsThere[sLanguages[i].disc];
    }
    return count;
}

/* The list of the languages whose disc is there. */
static void LanguageList(int x, int y, int w)
{
    static const char *labels[LANGUAGE_COUNT]; /* Ui_Select needs them after this call */
    int discs[LANGUAGE_COUNT], i, count = 0, now = 0;

    for (i = 0; i < LANGUAGE_COUNT; i++) {
        if (sIsThere[sLanguages[i].disc]) {
            if (sLanguages[i].disc == sGame) {
                now = count;
            }
            labels[count] = sLanguages[i].label;
            discs[count++] = sLanguages[i].disc;
        }
    }
    if (count > 0 && Ui_Select("Language", labels, count, x, y, w, &now)) {
        sGame = sSettings.game = discs[now];
        sNote[0] = 0;
        Save();
    }
}

static void TitlePage(void)
{
    static const UiColor bright = { 255, 240, 176 }, deep = { 232, 104, 52 };
    const int w = 124, x = (UI_WIDTH - w) / 2;
    const char *disc = GameDisc();
    int hasDisc = sGame != SETTINGS_NONE || disc[0] != 0;
    int y = hasDisc ? 107 : 126; /* the last button has the same place */
    int play, gallery, jukebox;

    DrawScene();
    Ui_Banner(36, 4, "DRAGON SEEDS", bright, deep);
    play = Ui_Button("Play", hasDisc ? "Play" : "Select your disc", x, y, w);
    gallery = hasDisc && Ui_Button("Gallery", "Gallery", x, y += 19, w);
    jukebox = hasDisc && Ui_Button("Jukebox", "Jukebox", x, y += 19, w);
    if (play || gallery || jukebox) {
        sStart = gallery ? STARTS_GALLERY : jukebox ? STARTS_JUKEBOX : STARTS_GAME;
        if (!hasDisc) {
            Ui_PickDisc();
        } else if (sGame == SETTINGS_NONE) { /* the settings of an older version, and no game data */
            StartPrepare(disc, 1, PAGE_TITLE);
            return;
        } else {
            sPlayAfter = 0;
            StartGame();
            return;
        }
    }
    if (Ui_Button("Configure", "Configure", x, y += 19, w)) {
        Open(PAGE_DISPLAY, NULL);
    }
    if (Ui_Button("Exit", "Exit", x, y += 19, w)) {
        sEnd = 1;
    }
    Ui_TextCenter(206, hasDisc ? FileName(disc) : "Select the .cue file of your Dragon Seeds disc.", gUiText);
    if (hasDisc && sNote[0] != 0) {
        Ui_TextCenter(219, sNote, gUiAccent);
    }
}

/* The top of each page behind Configure. */
static void ConfigureTop(void)
{
    static const struct {
        const char *name;
        Page page;
    } tabs[] = { { "Display", PAGE_DISPLAY }, { "Controls", PAGE_CONTROLS }, { "Rules", PAGE_RULES },
                 { "Extras", PAGE_EXTRAS }, { "Data", PAGE_DATA } };
    static const UiColor line = { 84, 98, 122 };
    Page now = sPage;
    size_t i;

    DrawPaper();
    for (i = 0; i < sizeof tabs / sizeof tabs[0]; i++) {
        if (Ui_Tab(tabs[i].name, MARGIN + (int)i * 50, 10, 47, now == tabs[i].page) && now != tabs[i].page) {
            Open(tabs[i].page, tabs[i].name);
        }
    }
    if (Ui_Button("Back", "Back", UI_WIDTH - MARGIN - 42, 10, 42) || Ui_Back()) {
        sNote[0] = 0;
        Open(PAGE_TITLE, "Configure");
    }
    Ui_Fill(MARGIN, 28, PAGE_WIDTH, 1, line);
}

/* One disc of the list. DISC is empty if the program does not know the file. The result is the y after it. */
static int DiscRow(int y, const char *label, const char *check, const char *disc, int isMissing)
{
    const int width = PAGE_WIDTH - 98;
    char folder[SETTINGS_PATH_ROOM];

    Ui_Text(MARGIN, y, width, label, gUiAccent);
    if (disc[0] == 0) {
        Ui_Text(MARGIN, y + UI_LINE, PAGE_WIDTH, "The program does not know the disc file. Add the disc again.", gUiError);
        return y + 2 * UI_LINE + 6;
    }
    Ui_Text(MARGIN, y + UI_LINE, width, FileName(disc), gUiText);
    if (isMissing) {
        Ui_Text(MARGIN, y + 2 * UI_LINE, PAGE_WIDTH, "The file is not there now. Add the disc again.", gUiError);
    } else {
        Set(folder, sizeof folder, "%.*s", (int)(FileName(disc) - disc), disc);
        Ui_Text(MARGIN, y + 2 * UI_LINE, PAGE_WIDTH, folder, gUiQuiet);
        if (Ui_Button(check, "Check this disc", UI_WIDTH - MARGIN - 92, y, 92)) {
            StartPrepare(disc, 0, PAGE_DATA);
            sKeepsGame = 1;
        }
    }
    return y + 3 * UI_LINE + 6;
}

static void DataPage(void)
{
    char check[32];
    int i, y = 36, rows = 0;

    ConfigureTop();
    for (i = 0; i < DISC_VERSION_COUNT; i++) {
        if (sIsThere[i]) {
            Set(check, sizeof check, "Check %s", gDiscVersions[i].name);
            y = DiscRow(y, sDiscNames[i], check, sSettings.discs[i], sIsMissing[i]);
            rows++;
        }
    }
    if (sSettings.old_disc[0] != 0) { /* an older version did not write which game it is */
        y = DiscRow(y, "Your disc", "Check old", sSettings.old_disc, 0);
        rows++;
    }
    if (rows == 0) {
        Ui_Text(MARGIN, y, 0, "You have not added a disc.", gUiText);
        y += UI_LINE + 6;
    }
    if (Ui_Button("Select disc", rows == 0 ? "Add your disc" : "Add or replace a disc", MARGIN, y, 124)) {
        Ui_PickDisc();
    }
    y += 18;
    if (sNote[0] != 0) {
        Ui_Text(MARGIN, y, PAGE_WIDTH, sNote, gUiAccent);
    }
    y = Ui_TextLines(MARGIN, y + 13, PAGE_WIDTH,
                     "Select the .cue file of your disc, US or Japanese. You can add the two. Keep each file: a "
                     "new version of the program can read it again to make the game data. The program does not change "
                     "the file.", gUiQuiet) + 4;
    Ui_Text(MARGIN, y, 0, "The folder of your saves and settings", gUiQuiet);
    Ui_TextLines(MARGIN, y + 11, PAGE_WIDTH, sHome, gUiText);
}

static void StartBind(int button, int isPad)
{
    sBindButton = button;
    sBindIsPad = isPad;
    sBindNote[0] = 0;
    sBindBack = sPage;
    Ui_StartCapture(isPad);
    Open(PAGE_CAPTURE, NULL);
}

/* The two buttons for the inputs of one row. */
static void BindButtons(int i, int x, int y, int cell)
{
    const SettingsButton *button = &gSettingsButtons[i];
    char name[48];

    Set(name, sizeof name, "%s key", button->label);
    if (Ui_Button(name, Settings_KeyName(sSettings.keys[i]), x, y, cell - 1)) {
        StartBind(i, 0);
    }
    Set(name, sizeof name, "%s pad", button->label);
    if (Ui_Button(name, Settings_PadLabel(sSettings.pads[i]), x + cell, y, cell - 1)) {
        StartBind(i, 1);
    }
}

static void ControlsPage(void)
{
    const int rows = SETTINGS_BUTTONS / 2, column = 151, cell = 54, label = 37;
    int i, side;

    ConfigureTop();
    for (side = 0; side < 2; side++) {
        Ui_Text(MARGIN + side * column + label, 33, 0, "Keyboard", gUiQuiet);
        Ui_Text(MARGIN + side * column + label + cell, 33, 0, "Controller", gUiQuiet);
    }
    for (i = 0; i < SETTINGS_BUTTONS; i++) {
        int x = MARGIN + i / rows * column, y = 44 + i % rows * 17;

        Ui_Text(x, y + 4, label - 2, gSettingsButtons[i].label, gUiText);
        BindButtons(i, x + label, y, cell);
    }
    if (Ui_Button("Default controls", "Use the default controls", MARGIN, 185, 140)) {
        Settings_SetDefaultControls(&sSettings);
        Save();
    }
    Ui_TextLines(MARGIN, 206, PAGE_WIDTH,
                 "The keyboard and the first controller are player 1. The second controller is player 2, and it uses "
                 "the same buttons.", gUiQuiet);
}

/* The button that had INPUT before gets the old one of this button. So no input has two uses. */
static void Bind(int input)
{
    int *inputs = sBindIsPad ? sSettings.pads : sSettings.keys, i;

    for (i = 0; i < SETTINGS_INPUTS && input != SETTINGS_NONE; i++) {
        if (inputs[i] == input) {
            inputs[i] = inputs[sBindButton];
        }
    }
    inputs[sBindButton] = input;
    Save();
}

static void CapturePage(void)
{
    const SettingsButton *button = &gSettingsButtons[sBindButton];
    char text[96];
    int input, ends = 0;

    DrawPaper();
    Set(text, sizeof text, "Press a %s for %s.", sBindIsPad ? "controller button" : "key", button->label);
    Ui_TextCenter(70, text, gUiAccent);
    Ui_TextCenter(90, sBindIsPad ? "To cancel, press a key." : "To cancel, press Escape or a controller button.", gUiQuiet);
    Ui_TextCenter(110, sBindNote, gUiError);
    if (Ui_Button("Remove", sBindIsPad ? "Use no button" : "Use no key", 58, 140, 98)) {
        Bind(SETTINGS_NONE);
        ends = 1;
    }
    if (Ui_Button("Cancel", "Cancel", 164, 140, 98)) {
        ends = 1;
    }
    switch (ends ? UI_CAPTURE_WAITS : Ui_Captured(&input)) {
    case UI_CAPTURE_DONE:
        if (!sBindIsPad && input == SDL_SCANCODE_F11) {
            Set(sBindNote, sizeof sBindNote, "F11 is for the full screen. Press another key.");
        } else if ((sBindIsPad ? Settings_PadLabel(input) : Settings_KeyName(input)) == NULL) {
            Set(sBindNote, sizeof sBindNote, "The program cannot use this one. Press another %s.",
                sBindIsPad ? "button" : "key");
        } else {
            Bind(input);
            ends = 1;
        }
        break;
    case UI_CAPTURE_CANCELED:
        ends = 1;
        break;
    default:
        break;
    }
    if (ends) {
        Ui_StopCapture();
        Set(text, sizeof text, "%s %s", button->label, sBindIsPad ? "pad" : "key");
        Open(sBindBack, text);
    }
}

static void DisplayPage(void)
{
    static const char *const filters[FILTERS] = {
        [FILTER_SHARP] = "Sharp: clear pixels",
        [FILTER_SMOOTH] = "Smooth: soft pixels",
        [FILTER_CRT] = "CRT: an old television",
    };
    static const char *const ratios[WIDE_RATIOS] = {
        [WIDE_4_3] = "4:3, as the PlayStation",
        [WIDE_16_10] = "16:10",
        [WIDE_16_9] = "16:9",
        [WIDE_21_9] = "21:9",
    };
    static const char *const resolutions[GPU_SCALE_MAX] = {
        "1x: as the PlayStation", "2x: 640 x 480", "3x: 960 x 720", "4x: 1280 x 960", "5x: 1600 x 1200",
        "6x: 1920 x 1440", "7x: 2240 x 1680", "8x: 2560 x 1920", "9x: 2880 x 2160, for 4K",
    };
    static const char *const graphics[GRAPHICS_COUNT] = {
        [GRAPHICS_AUTOMATIC] = "Automatic",
        [GRAPHICS_PROCESSOR] = "Processor: slow",
        [GRAPHICS_VULKAN] = "Vulkan",
        [GRAPHICS_DIRECT3D12] = "Direct3D 12",
    };
    static const char *const syncs[SYNC_COUNT] = {
        [SYNC_VSYNC] = "VSync: even movement",
        [SYNC_MAILBOX] = "Mailbox: newest picture",
        [SYNC_IMMEDIATE] = "Immediate: least delay",
    };
#ifdef _WIN32
    const int hasDirect3d = 1;
#else
    const int hasDirect3d = sSettings.graphics == GRAPHICS_DIRECT3D12; /* only from a file of Windows */
#endif
    const int x = 118, w = 140;
    int y = 36, isChanged, resolution = sSettings.resolution - 1, drawer = (int)sSettings.graphics, sync = (int)sSettings.screen_sync;

    ConfigureTop();
    Ui_Text(MARGIN, y + 4, 0, "Language", gUiText);
    if (LanguagesThere() > 0) {
        LanguageList(x, y, w);
    } else {
        Ui_Text(x, y + 4, 0, "No disc", gUiQuiet);
    }
    /* The page is full with the text of the first two rows, so the program shows them only when the player needs them. */
    y += 19;
    if (LanguagesThere() < LANGUAGE_COUNT) {
        y = Ui_TextLines(MARGIN, y - 1, PAGE_WIDTH, "Each disc has one language. Add your discs on the page Data.", gUiQuiet) + 3;
    }
    Ui_Text(MARGIN, y + 4, 0, "Picture filter", gUiText);
    isChanged = Ui_Select("Picture filter", filters, FILTERS, x, y, w, &sSettings.filter);
    if (sSettings.filter == FILTER_CRT &&
        Ui_Button("CRT options", "Options", x + w + 4, y, UI_WIDTH - MARGIN - (x + w + 4))) {
        Open(PAGE_CRT, NULL);
    }
    y += 19;
    if (sSettings.filter == FILTER_CRT) {
        y = Ui_TextLines(MARGIN, y - 1, PAGE_WIDTH, "This filter needs Vulkan or Direct3D 12.", gUiQuiet) + 3;
    }
    Ui_Text(MARGIN, y + 4, 0, "Picture shape", gUiText);
    isChanged |= Ui_Select("Picture shape", ratios, WIDE_RATIOS, x, y, w, &sSettings.ratio);
    y = Ui_TextLines(MARGIN, y + 18, PAGE_WIDTH,
                     "A wide picture shows more of the battles and of the town.", gUiQuiet) + 3;
    Ui_Text(MARGIN, y + 4, 0, "Resolution", gUiText);
    if (Ui_Select("Resolution", resolutions, GPU_SCALE_MAX, x, y, w, &resolution)) {
        sSettings.resolution = resolution + 1;
        isChanged = 1;
    }
    y = Ui_TextLines(MARGIN, y + 18, PAGE_WIDTH,
                     sSettings.filter == FILTER_SHARP
                         ? "For battles and some scenes. 9x needs a graphics card."
                         : "For battles and some scenes. This filter hides most of it.",
                     gUiQuiet) + 3;
    Ui_Text(MARGIN, y + 4, 0, "Draw it with", gUiText);
    if (Ui_Select("Draw it with", graphics, hasDirect3d ? GRAPHICS_COUNT : GRAPHICS_DIRECT3D12, x, y, w, &drawer)) {
        sSettings.graphics = (Graphics)drawer;
        isChanged = 1;
    }
    y += 19;
    Ui_Text(MARGIN, y + 4, 0, "Screen sync", gUiText);
    if (Ui_Select("Screen sync", syncs, SYNC_COUNT, x, y, w, &sync)) {
        sSettings.screen_sync = (ScreenSync)sync;
        isChanged = 1;
    }
    y += 20;
    isChanged |= Ui_Check("Use only whole multiples of the picture", MARGIN, y, &sSettings.whole_multiples);
    y += 14;
    isChanged |= Ui_Check("Start the game in full screen (F11)", MARGIN, y, &sSettings.full_screen);
    y += 14;
    isChanged |= Ui_Check("Show 60 pictures a second (trial)", MARGIN, y, &sSettings.smooth_battles);
    if (isChanged) {
        Save();
    }
}

/* The options of the CRT filter. Display opens this page, so it has no tabs. */
static void CrtPage(void)
{
    static const char *const masks[CRT_MASKS] = {
        [CRT_MASK_OFF] = "Off",
        [CRT_MASK_LINES] = "Dark lines",
        [CRT_MASK_COLORS] = "Color stripes",
    };
    const int x = 112;
    int i, y = 36, isChanged = 0;

    DrawPaper();
    Ui_Text(MARGIN, 14, 0, "The options of the CRT filter", gUiAccent);
    Ui_Fill(MARGIN, 28, PAGE_WIDTH, 1, gUiQuiet);
    for (i = 0; i < CRT_SLIDERS; i++, y += 14) {
        const SettingsCrtOption *option = &gSettingsCrtOptions[i];
        char text[16];

        Set(text, sizeof text, "%d.%02d", sSettings.crt[i] / 100, sSettings.crt[i] % 100);
        Ui_Text(MARGIN, y + 1, 0, option->label, gUiText);
        isChanged |= Ui_Slider(option->label, text, x, y, 160, option->least, option->most, option->step,
                               &sSettings.crt[i]);
    }
    y += 2;
    Ui_Text(MARGIN, y + 4, 0, "Screen mask", gUiText);
    isChanged |= Ui_Select("Screen mask", masks, CRT_MASKS, x, y, 110, &sSettings.crt_mask);
    y += 22;
    for (i = CRT_SLIDERS; i < CRT_OPTIONS; i++) {
        int place = i - CRT_SLIDERS;

        isChanged |= Ui_Check(gSettingsCrtOptions[i].label, MARGIN + place % 2 * 150, y + place / 2 * 14, &sSettings.crt[i]);
    }
    y = Ui_TextLines(MARGIN, y + 4 * 14 + 2, PAGE_WIDTH,
                     "Gamma has an effect only with natural colors. A change starts with the next game.", gUiQuiet) + 4;
    if (Ui_Button("Default options", "Use the default options", MARGIN, y, 140)) {
        Settings_SetDefaultCrt(&sSettings);
        isChanged = 1;
    }
    if (isChanged) {
        Save();
    }
    if (Ui_Button("Back", "Back", UI_WIDTH - MARGIN - 60, y, 60) || Ui_Back()) {
        Open(PAGE_DISPLAY, "CRT options");
    }
}

static void ExtrasPage(void)
{
    const int x = 118, cell = 71;
    int y;

    ConfigureTop();
    Ui_Text(x, 36, 0, "Keyboard", gUiQuiet);
    Ui_Text(x + cell, 36, 0, "Controller", gUiQuiet);
    Ui_Text(MARGIN, 51, x - MARGIN, gSettingsButtons[SETTINGS_2X_SPEED].label, gUiText);
    BindButtons(SETTINGS_2X_SPEED, x, 47, cell);
    y = Ui_TextLines(MARGIN, 68, PAGE_WIDTH,
                     "In this mode, the game goes two times as fast. The music and the movies keep their speed. Press the "
                     "key or the controller button during the game to turn the mode on or off.", gUiQuiet) + 4;
    Ui_TextLines(MARGIN, y, PAGE_WIDTH,
                 "If a button of the game has the same key or controller button, the two exchange them. The game does not use "
                 "L stick and R stick, so you can select one of them.", gUiQuiet);
}

static void RulesPage(void)
{
    int isRecommended = sSettings.rules == RULES_RECOMMENDED, y;

    ConfigureTop();
    if (Ui_Check("Use the recommended rules", MARGIN, 42, &isRecommended)) {
        sSettings.rules = isRecommended ? RULES_RECOMMENDED : RULES_ORIGINAL;
        Save();
    }
    y = Ui_TextLines(MARGIN, 60, PAGE_WIDTH,
                     "The US game and the Japanese game are different in some rules. The recommended rules use the "
                     "better one in the two games:", gUiQuiet) + 4;
    y = Ui_TextLines(MARGIN, y, PAGE_WIDTH, "- You can skip the logo, the demo battle and the ending.", gUiText);
    y = Ui_TextLines(MARGIN, y, PAGE_WIDTH, "- A dragon that you catch in the forest has a correct rank.", gUiText);
    y = Ui_TextLines(MARGIN, y, PAGE_WIDTH, "- A lost title defense has three possible result texts.", gUiText);
    y = Ui_TextLines(MARGIN, y, PAGE_WIDTH, "- US: a pause during a trade does not stop the music.", gUiText);
    y = Ui_TextLines(MARGIN, y, PAGE_WIDTH, "- The forest and the team battle have random dragons if no memory card has a "
                     "save of another game.", gUiText) + 4;
    Ui_TextLines(MARGIN, y, PAGE_WIDTH, "Without them, the game plays as it does on your disc. A change starts with "
                 "the next game.", gUiQuiet);
}

static void PreparePage(void)
{
    int code;

    DrawPaper();
    Ui_TextCenter(70, FileName(sNewDisc), gUiText);
    Ui_TextCenter(92, sChildWork, gUiAccent);
    Ui_Progress(60, 108, 200, sChildPart);
    if (Ui_Button("Stop", "Stop", 110, 140, 100) || Ui_Back()) {
        StopChild();
        Open(sPrepareBack, NULL);
        return;
    }
    if (ChildHasEnded(&code)) {
        PrepareEnded(code);
    }
}

static void MessagePage(void)
{
    DrawPaper();
    Ui_TextCenter(30, sMessageTitle, gUiError);
    Ui_TextLines(MARGIN + 8, 52, PAGE_WIDTH - 16, sMessage, gUiText);
    if (sMessageHasDisc && Ui_Button("Select disc", "Select another disc", 32, 212, 124)) {
        Ui_PickDisc();
    }
    if (Ui_Button("Back", "Back", sMessageHasDisc ? 164 : 98, 212, 124) || Ui_Back()) {
        Open(sMessageBack, NULL);
    }
}

static void DrawPage(void)
{
    switch (sPage) {
    case PAGE_TITLE: TitlePage(); break;
    case PAGE_DISPLAY: DisplayPage(); break;
    case PAGE_CRT: CrtPage(); break;
    case PAGE_CONTROLS: ControlsPage(); break;
    case PAGE_RULES: RulesPage(); break;
    case PAGE_EXTRAS: ExtrasPage(); break;
    case PAGE_DATA: DataPage(); break;
    case PAGE_CAPTURE: CapturePage(); break;
    case PAGE_PREPARE: PreparePage(); break;
    case PAGE_MESSAGE: MessagePage(); break;
    }
}

/* --------------------------------------------------------------- the check */

static void StepFailed(const char *line, const char *cause) PLATFORM_NORETURN;

static void StepFailed(const char *line, const char *cause)
{
    printf("The step %d (%s) failed: %s. The page has:\n", sStepNumber, line, cause);
    Ui_TestPrint();
    fflush(stdout);
    StopChild();
    exit(1);
}

static int PadOf(const char *label)
{
    int i;

    for (i = 0; i <= SETTINGS_PAD_RIGHT_TRIGGER; i++) {
        const char *is = Settings_PadLabel(i);

        if (is != NULL && strcmp(is, label) == 0) {
            return i;
        }
    }
    return SETTINGS_NONE;
}

/* The next step: the result is 0 at the end of the file. The line stays for a message. */
static int ReadStep(char *line, size_t room)
{
    while (fgets(line, (int)room, sSteps) != NULL) {
        sStepNumber++;
        line[strcspn(line, "\r\n")] = 0;
        if (line[0] != 0 && line[0] != '#') {
            return 1;
        }
    }
    return 0;
}

/* Do one step in each second frame, because a page changes in the frame after its button. */
static void NextStep(void)
{
    static char line[SETTINGS_PATH_ROOM + 16];
    static int frame, waits;
    static Uint64 start;
    const char *rest;

    if (waits) {
        if (sChild != NULL) {
            if (SDL_GetTicks() - start > WAIT_LIMIT_MILLISECONDS) {
                StepFailed(line, "the program did not end");
            }
            return;
        }
        waits = 0;
        frame = 0;
    }
    if (++frame % 2 != 0) {
        return;
    }
    if (Ui_TestPressWaits()) {
        StepFailed(line, "the page does not have this widget");
    }
    if (!ReadStep(line, sizeof line)) {
        sEnd = 1;
        return;
    }
    rest = strchr(line, ' ');
    rest = rest != NULL ? rest + 1 : "";
    if (strncmp(line, "press ", 6) == 0) {
        Ui_TestPress(rest);
    } else if (strncmp(line, "key ", 4) == 0) {
        if (!Ui_TestKey(rest)) {
            StepFailed(line, "there is no such key");
        }
    } else if (strncmp(line, "pad ", 4) == 0) {
        if (PadOf(rest) == SETTINGS_NONE) {
            StepFailed(line, "there is no such button");
        }
        Ui_TestPad(PadOf(rest));
    } else if (strncmp(line, "click ", 6) == 0) {
        int x, y;

        if (sscanf(rest, "%d %d", &x, &y) != 2) {
            StepFailed(line, "give two numbers");
        }
        Ui_TestClick(x, y);
    } else if (strncmp(line, "pick", 4) == 0) {
        if (!Ui_TestPicking()) {
            StepFailed(line, "the file dialog is not open");
        }
        Ui_TestPick(rest);
    } else if (strcmp(line, "wait") == 0) {
        /* A short program can end before this step. */
        if (sChild == NULL && !sChildStarted) {
            StepFailed(line, "no program started");
        }
        sChildStarted = 0;
        waits = 1;
        start = SDL_GetTicks();
    } else if (strncmp(line, "see ", 4) == 0) {
        if (!Ui_TestSaw(rest)) {
            StepFailed(line, "the page does not have this text");
        }
    } else if (strncmp(line, "not ", 4) == 0) {
        if (Ui_TestSaw(rest)) {
            StepFailed(line, "the page has this text");
        }
    } else if (strncmp(line, "focus ", 6) == 0) {
        if (strcmp(Ui_TestFocus(), rest) != 0) {
            StepFailed(line, Ui_TestFocus());
        }
    } else if (strncmp(line, "shot ", 5) == 0) {
        Ui_TestShot(rest);
    } else if (strcmp(line, "print") == 0) {
        Ui_TestPrint();
    } else if (strcmp(line, "end") == 0) {
        StepFailed(line, "the launcher did not end");
    } else {
        StepFailed(line, "there is no such step");
    }
}

/* The launcher ended. All steps must be done, or the next one must be "end". */
static void CheckLastStep(void)
{
    char line[SETTINGS_PATH_ROOM + 16];

    if (ReadStep(line, sizeof line) && strcmp(line, "end") != 0) {
        StepFailed(line, "the launcher ended before it");
    }
}

/* ---------------------------------------------------------------- the loop */

int Launcher_Run(const char *home, const char *steps)
{
    int code;

    sHome = home;
    if (steps != NULL) {
        sSteps = fopen(steps, "rb");
        if (sSteps == NULL) {
            Platform_Stop("The program cannot read the file of steps %s.", steps);
        }
    }
    if (sSteps == NULL) { /* before the window too: the settings file can have an error */
        Platform_SetStopFunction(ShowStop);
    }
    Settings_Load(&sSettings, home);
    FindGames();
    Ui_Open(TITLE, steps != NULL);
    while (!sEnd) {
        if (sChild != NULL && sChildIsGame) { /* the window is not on the screen */
            if (ChildHasEnded(&code)) {
                GameEnded(code);
            } else {
                SDL_PumpEvents();
                SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_GAMEPAD_ADDED - 1);
                SDL_Delay(20);
            }
            if (sSteps != NULL && !sEnd) {
                NextStep();
            }
            continue;
        }
        if (!Ui_FrameBegin()) {
            break;
        }
        PickedDisc();
        DrawPage();
        Ui_FrameEnd();
        if (sSteps != NULL && !sEnd) {
            NextStep();
        }
    }
    if (sSteps != NULL) {
        CheckLastStep();
    }
    StopChild();
    Ui_Close();
    return 0;
}
