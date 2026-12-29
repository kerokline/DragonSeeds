/*
 * The window of the player (window.h), with SDL3.
 *
 * The time of the host changes only when a frame comes, never what is in it: the game sees
 * the frame clock (frame_clock.h), and the buttons that this part sets.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "controller.h"
#include "crt.h"
#include "display.h"
#include "fine_card.h"
#include "frame_clock.h"
#include "gpu.h"
#include "platform.h"
#include "refresh.h"
#include "settings.h"
#include "sound.h"
#include "spu.h"
#include "window.h"
#include "window_drag.h"

#define TITLE "Dragon Seeds"

/* The full picture of an NTSC television: 4 by 3, and its ranges in clocks and lines
   (psx-spx, "GPU Display Control Commands"). */
#define SCREEN_CLOCKS 2560
#define SCREEN_LINES 240
/* The window starts with at most this number of lines for each line of the picture. */
#define START_SCALE 4

/* The time of one vertical blank: 263 lines of 3413 clocks, at 53.693175 MHz (psx-spx,
   "GPU Timings"). This is about 59.8 in one second. With VSync, it is the time of the screen (ReadScreen). */
#define FRAME_NANOSECONDS (3413.0 * 263.0 / 0.053693175)
/* After a stop of this length, the program does not try to make up for the lost time. */
#define MOST_LATE_NANOSECONDS 100000000.0

/* With VSync, the game follows a screen that has this part of difference at most: 60 Hz is 0.3 % faster. */
#define SCREEN_DIFFERENCE 0.01
/* The place of a present between two refreshes. The system takes a picture some time before the refresh, so the middle is not
   the best place: a present can come late, but not soon. */
#define SCREEN_PLACE 0.25
/* In each frame, the program corrects this part of the distance to that place. */
#define SCREEN_CORRECTS 0.1

/* A present that does not wait for the screen needs less than 1 ms. After this number of presents that wait, less the number of
   those that do not, the mailbox does not work now (SetSync). */
#define PRESENT_WAITS 4000000 /* nanoseconds */
#define MOST_WAITS 20

/* The note about the speed, in frames of the window. */
#define SPEED_NOTE_FRAMES 90
#define SPEED_NOTE_PLACE 8

#define TRIGGER_HELD 8000 /* of 32767 */
#define RUMBLE_MILLISECONDS 1000
#define RUMBLE_FRAMES 30 /* start it again before it ends */

/* The sound that waits in the host, in vertical blanks. A smaller value can make gaps. */
#define SOUND_WAIT 4
#define SOUND_WAIT_MAX 12
/* The largest change of the speed of the sound. A person cannot hear it. */
#define SOUND_CHANGE 0.005f
#define SOUND_FRAME_BYTES 4 /* left and right */

/* A lost graphics device comes back after some frames. After this number, the program stops. If the device draws the fine
   pictures too, the program first tries a renderer with no such device. */
#define MOST_FAILURES 300
#define CARD_FAILURES 120

#define COUNT(array) (sizeof(array) / sizeof((array)[0]))

typedef struct {
    SDL_Gamepad *pad; /* null if the port has no controller of the host */
    int small, large; /* the motors that the host has now */
    int frames;       /* since the last call for the motors */
    int holdsSpeed;   /* the player holds the button of the 2x speed mode */
} HostPort;

static SDL_Window *sWindow;
static SDL_Renderer *sRenderer;
static SDL_Texture *sTexture;
static int sTextureWidth, sTextureHeight;
static unsigned int sTextureNumber; /* the number of the picture in the texture (display.h), or 0 */
static bool sTextureIsFine;
static FineTexture *sCardPicture; /* the pixels of sTexture if they are of fine_card.h, or null */
static bool sUsesCard; /* the renderer has the device of fine_card.h */
static const char *sNote;
static int sHasCrt; /* the renderer has the CRT filter */
static int sSides; /* the more columns at each side of the picture */
static int sFailures; /* the frames that the program could not show, one after the other */
static double sFrameTime = FRAME_NANOSECONDS; /* of a vertical blank at the normal speed */
static ScreenSync sSync; /* the setting, or the mailbox if this screen cannot have VSync */
static double sRefreshTime; /* with VSync, the time between two refreshes of the screen */
static bool sIsMailboxBad; /* its presents wait for the screen */
static int sPresentWaits;
static bool sWasLeftOut; /* the window did not show the last frame */
static FILE *sLog; /* or null (Window_SetLog) */
static double sNextFrame; /* the time of the next vertical blank. 0: start now */

static SDL_AudioStream *sSound; /* null if the host has no audio device */

static int sHasControllers;
static HostPort sPorts[CONTROLLER_PORTS];
static unsigned int sHeldKeys;
static Settings sSettings;
static int sHasSettings;
static const DisplayPicture *(*sPictureFunction)(void);
static int sEndsWithEscape;
static int sHasSpeedKey;
static int sSpeedNote; /* the frames that the note about the speed stays */
static char *sEntry; /* the text that the player writes, or null */
static size_t sEntryRoom;
static WindowEntry sEntryState;

static void Check(bool ok, const char *work)
{
    if (!ok) {
        Platform_Stop("The program cannot %s: %s.", work, SDL_GetError());
    }
}

static void ShowStop(const char *message)
{
    /* The full message is also in stderr, so an error of the dialog has no effect. */
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Dragon Seeds stopped", message, sWindow);
}

static int AskAgain(const char *message)
{
    static const SDL_MessageBoxButtonData buttons[] = {
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Try again" },
        { 0, 0, "Stop the game" },
    };
    SDL_MessageBoxData box;
    int button = 0;

    SDL_zero(box);
    box.flags = SDL_MESSAGEBOX_WARNING;
    box.window = sWindow;
    box.title = "Dragon Seeds waits";
    box.message = message;
    box.numbuttons = (int)COUNT(buttons);
    box.buttons = buttons;
    /* If the host cannot show the dialog, or the player closes it, the program stops. */
    return SDL_ShowMessageBox(&box, &button) && button == 1;
}

/*
 * One vertical blank of sound. The clock of the audio device is not that of the window, so
 * the count of the samples that wait goes up or down slowly. This part changes the speed of
 * the sound by a very small part to hold the count. The samples of the program do not change.
 */
static void PlaySound(const short *samples, int frames)
{
    static const short silence[SOUND_FRAME_MAX * 2];
    const int target = SOUND_WAIT * SOUND_FRAME_MAX;
    int waits = SDL_GetAudioStreamQueued(sSound) / SOUND_FRAME_BYTES;
    float change;
    int i;

    if (waits == 0) { /* the start, or a stop of the program */
        for (i = 0; i < SOUND_WAIT; i++) {
            SDL_PutAudioStreamData(sSound, silence, sizeof(silence));
        }
        waits = target;
    }
    if (waits > SOUND_WAIT_MAX * SOUND_FRAME_MAX) {
        return; /* the host does not play the sound at this time */
    }
    change = (float)(waits - target) / (float)target;
    change = change < -1 ? -1 : change > 1 ? 1 : change;
    /* A game that follows the screen gives its samples at the speed of the screen. */
    SDL_SetAudioStreamFrequencyRatio(sSound, (float)(FRAME_NANOSECONDS / sFrameTime) * (1 + change * SOUND_CHANGE));
    SDL_PutAudioStreamData(sSound, samples, frames * SOUND_FRAME_BYTES);
}

/* A computer with no audio device can also run the game. */
static void OpenSound(void)
{
    static const SDL_AudioSpec form = { SDL_AUDIO_S16, 2, SPU_RATE };

    if (SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        sSound = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &form, NULL, NULL);
    }
    if (sSound == NULL || !SDL_ResumeAudioStreamDevice(sSound)) {
        fprintf(stderr, "The program cannot play sound: %s.\n", SDL_GetError());
        return;
    }
    Sound_SetOutput(PlaySound);
}

/* The width of the picture with its sides. One unit is a column of the 320, or a line of the 240. */
static int ScreenWidth(void)
{
    return GPU_PICTURE_WIDTH + 2 * sSides;
}

/* The largest whole multiple that goes on the screen of the player, but not more than START_SCALE. */
static int StartScale(void)
{
    SDL_Rect screen;
    int scale = START_SCALE;

    if (SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &screen)) {
        while (scale > 1 && (ScreenWidth() * scale > screen.w || SCREEN_LINES * scale > screen.h)) {
            scale--;
        }
    }
    return scale;
}

static void SetPictureSize(void)
{
    /* A window that is smaller than the picture has no whole multiple. SDL then cuts the picture. */
    Check(SDL_SetRenderLogicalPresentation(sRenderer, ScreenWidth(), SCREEN_LINES,
                                           sSettings.whole_multiples ? SDL_LOGICAL_PRESENTATION_INTEGER_SCALE
                                                                     : SDL_LOGICAL_PRESENTATION_LETTERBOX),
          "set the size of the picture");
}

/* SDL can make the window again for a renderer, so call this after each OpenRenderer. */
static void UseDrag(void)
{
    const DragPicture picture = { ScreenWidth(), SCREEN_LINES, sSettings.whole_multiples };

    Drag_Use(sWindow, &picture);
}

/* The CRT filter needs its own renderer. With no such renderer, the game still runs. The renderer has the device that
   draws the fine pictures, so these pictures stay on the graphics card. */
static bool MakeRenderer(void)
{
    SDL_GPUDevice *device = FineCard_HasFailed() ? NULL : FineCard_Device();

    sHasCrt = 0;
    sUsesCard = device != NULL;
    if (sSettings.filter == FILTER_CRT) {
        sRenderer = Crt_CreateRenderer(sWindow, &sSettings, device);
        if (sRenderer != NULL) {
            sHasCrt = 1;
            return true;
        }
        fprintf(stderr, "The program cannot use the CRT filter: %s. It uses the sharp filter.\n", SDL_GetError());
        SDL_SetWindowTitle(sWindow, TITLE " (this computer cannot use the CRT filter)");
    }
    if (sUsesCard) {
        sRenderer = SDL_CreateGPURenderer(device, sWindow);
        if (sRenderer != NULL) {
            return true;
        }
        FineCard_Fail(SDL_GetError());
        sUsesCard = false;
    }
    sRenderer = SDL_CreateRenderer(sWindow, NULL);
    return sRenderer != NULL;
}

/* ---- The screen ---- */

/* The way that the screen gets a picture. Only the GPU renderer of SDL has the mailbox. With another renderer, a window has the
   same result, because the system makes the picture of the screen from the newest picture of each window.

   VSync uses the mailbox too, and not the VSync of the graphics card. That one keeps the pictures in a line. The card then holds
   the work of the renderer (fine_card.c) until the line moves, and the pictures are late (docs/performance.md, "Screen sync").

   In some runs, the driver makes the mailbox wait too. The window then gives the pictures at once, at the same times as before. */
static void SetSync(void)
{
    SDL_GPUDevice *device = SDL_GetGPURendererDevice(sRenderer);
    const SDL_GPUPresentMode mode = sIsMailboxBad ? SDL_GPU_PRESENTMODE_IMMEDIATE : SDL_GPU_PRESENTMODE_MAILBOX;

    /* The time of the program still gives the pictures. So an error does not stop it. */
    if (sSync == SYNC_IMMEDIATE || device == NULL ||
        !SDL_WindowSupportsGPUPresentMode(device, sWindow, mode)) {
        return;
    }
    /* The mailbox needs three pictures: one on the screen, one that waits and one to draw in. SDL makes two, and then Direct3D
       12 waits for the screen. Set this first, because the second call makes the pictures. */
    if (!SDL_SetGPUAllowedFramesInFlight(device, 3) ||
        !SDL_SetGPUSwapchainParameters(device, sWindow, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, mode)) {
        fprintf(stderr, "The program cannot use the selected screen sync: %s.\n", SDL_GetError());
    }
}

/* With VSync, a vertical blank of the game has the time of one or more refreshes of the screen. That is possible only if the two
   times are near, and if the host tells the refreshes. If not, the mailbox is the best way. */
static void ReadScreen(void)
{
    const SDL_DisplayMode *mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(sWindow));
    const double rate = mode != NULL ? mode->refresh_rate : 0;
    const bool hasRefreshes = (sSettings.screen_sync == SYNC_VSYNC || sLog != NULL) && Refresh_Follow(sWindow, rate);
    const double count = SDL_floor(FRAME_NANOSECONDS * rate / 1e9 + 0.5);

    sSync = sSettings.screen_sync;
    sFrameTime = FRAME_NANOSECONDS;
    if (sSync != SYNC_VSYNC) {
        return;
    }
    if (hasRefreshes && count >= 1 && SDL_fabs(count * 1e9 / rate / FRAME_NANOSECONDS - 1) < SCREEN_DIFFERENCE) {
        sRefreshTime = 1e9 / rate;
        sFrameTime = count * sRefreshTime;
    } else {
        sSync = SYNC_MAILBOX;
    }
}

/* The window can go to another screen, so call this again after such a move. */
static void UseScreen(void)
{
    sIsMailboxBad = false;
    sPresentWaits = 0;
    ReadScreen();
    SetSync();
}

/* A present had the time LENGTH, in nanoseconds. */
static void CheckPresent(Uint64 length)
{
    if (sSync == SYNC_IMMEDIATE || sIsMailboxBad) {
        return;
    }
    if (length < PRESENT_WAITS) {
        sPresentWaits = SDL_max(sPresentWaits - 1, 0);
    } else if (++sPresentWaits >= MOST_WAITS) {
        fputs("The pictures wait for the screen, so the program now gives them at once.\n", stderr);
        sIsMailboxBad = true;
        SetSync();
    }
}

static bool OpenRenderer(void)
{
    if (!MakeRenderer()) {
        return false;
    }
    UseScreen();
    return true;
}

void Window_UseSync(ScreenSync sync)
{
    if (!sHasSettings) {
        Settings_SetDefaults(&sSettings);
        sHasSettings = 1;
    }
    sSettings.screen_sync = sync;
}

void Window_UseSettings(const Settings *settings)
{
    sSettings = *settings;
    sHasSettings = 1;
}

void Window_SetPictureFunction(const DisplayPicture *(*function)(void))
{
    sPictureFunction = function;
}

void Window_SetNote(const char *note)
{
    sNote = note;
}

void Window_UseSpeedKey(void)
{
    sHasSpeedKey = 1;
}

void Window_EndWithEscape(void)
{
    sEndsWithEscape = 1;
}

int Window_StartEntry(char *text, size_t room)
{
    if (sWindow == NULL) {
        return 0;
    }
    Check(SDL_StartTextInput(sWindow), "read a text from the keyboard");
    sEntry = text;
    sEntryRoom = room;
    sEntryState = WINDOW_ENTRY_WAITS;
    sHeldKeys = 0;
    return 1;
}

WindowEntry Window_Entry(void)
{
    return sEntryState;
}

void Window_StopEntry(void)
{
    SDL_StopTextInput(sWindow);
    sEntry = NULL;
}

const char *Window_ButtonLabel(unsigned int button)
{
    const char *label = NULL;
    int i;

    for (i = 0; i < SETTINGS_BUTTONS; i++) {
        if (gSettingsButtons[i].button == button) {
            label = sPorts[0].pad != NULL ? Settings_PadLabel(sSettings.pads[i]) : Settings_KeyName(sSettings.keys[i]);
        }
    }
    return label != NULL ? label : "none";
}

void Window_UseSides(int columns)
{
    sSides = columns;
}

/* The other thread must not use the graphics card while SDL closes the window. */
static void Quit(void)
{
    FineCard_Stop();
    SDL_Quit();
}

void Window_Open(int hasControllers)
{
    char title[256];
    int scale;

    if (!sHasSettings) {
        Settings_SetDefaults(&sSettings);
    }
    SDL_SetMainReady();
    SDL_SetHint(SDL_HINT_APP_NAME, TITLE);
    Check(SDL_Init(SDL_INIT_VIDEO | (hasControllers ? SDL_INIT_GAMEPAD : 0)), "start SDL");
    atexit(Quit);
    scale = StartScale();
    /* SDL can make the window again for the renderer, so the player sees it only after that. */
    SDL_snprintf(title, sizeof(title), sNote != NULL ? TITLE " (%s)" : TITLE, sNote);
    sWindow = SDL_CreateWindow(title, ScreenWidth() * scale, SCREEN_LINES * scale,
                               SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY |
                                   (sSettings.full_screen ? SDL_WINDOW_FULLSCREEN : 0));
    Check(sWindow != NULL && OpenRenderer(), "open the window");
    UseDrag();
    SDL_ShowWindow(sWindow);
    SetPictureSize();
    Platform_SetStopFunction(ShowStop);
    Platform_SetAskFunction(AskAgain);
    OpenSound();
    sHasControllers = hasControllers;
    if (hasControllers) {
        /* The keyboard is always there, so port 1 always has a controller. SDL gives an
           event for each controller that is there now. */
        Controller_Connect(0, CONTROLLER_DUALSHOCK);
    }
}

/* The next frame makes the texture again. */
static void DropTexture(void)
{
    SDL_DestroyTexture(sTexture);
    sTexture = NULL;
    FineCard_Release(sCardPicture); /* after the texture that uses it */
    sCardPicture = NULL;
    sTextureWidth = 0;
    sTextureHeight = 0;
    sTextureNumber = 0;
}

/* SDL cannot get this graphics device back, so the window needs a new one. */
static void ReplaceRenderer(void)
{
    DropTexture();
    Crt_Close();
    SDL_DestroyRenderer(sRenderer);
    Check(OpenRenderer(), "use the graphics device again");
    UseDrag();
    SetPictureSize();
}

static SDL_ScaleMode ScaleMode(void)
{
    if (sHasCrt) {
        return SDL_SCALEMODE_NEAREST; /* the filter makes whole multiples */
    }
    return sSettings.filter == FILTER_SMOOTH ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_PIXELART;
}

/* PLACE is in the units of ScreenWidth. The CRT filter needs its size in pixels of the screen. */
static bool DrawCrt(const SDL_FRect *place)
{
    SDL_FRect screen;
    float scale;

    if (!SDL_GetRenderLogicalPresentationRect(sRenderer, &screen)) {
        return false;
    }
    scale = screen.w / (float)ScreenWidth();
    return Crt_Draw(sTexture, sTextureWidth, sTextureHeight, place, place->w * scale, place->h * scale);
}

/* Make sTexture from a picture of the graphics card. No pixel goes to the memory of the program. */
static bool UseCardPicture(const DisplayPicture *picture)
{
    /* These filters make the look of a picture from its lines, so give them the lines of the PS1. */
    bool isSmall = sHasCrt || sSettings.filter == FILTER_SMOOTH;
    FineTexture *next = isSmall ? FineCard_Shrink(picture->card) : picture->card;
    SDL_PropertiesID properties;

    if (next == NULL) {
        return false;
    }
    if (!isSmall) {
        FineCard_Keep(next);
    }
    DropTexture();
    sCardPicture = next;
    sTextureWidth = isSmall ? picture->width / picture->scale : picture->width;
    sTextureHeight = isSmall ? picture->height / picture->scale : picture->height;
    properties = SDL_CreateProperties();
    SDL_SetPointerProperty(properties, SDL_PROP_TEXTURE_CREATE_GPU_TEXTURE_POINTER, FineCard_Texture(next));
    SDL_SetNumberProperty(properties, SDL_PROP_TEXTURE_CREATE_FORMAT_NUMBER, SDL_PIXELFORMAT_RGBA32);
    SDL_SetNumberProperty(properties, SDL_PROP_TEXTURE_CREATE_ACCESS_NUMBER, SDL_TEXTUREACCESS_STATIC);
    SDL_SetNumberProperty(properties, SDL_PROP_TEXTURE_CREATE_WIDTH_NUMBER, sTextureWidth);
    SDL_SetNumberProperty(properties, SDL_PROP_TEXTURE_CREATE_HEIGHT_NUMBER, sTextureHeight);
    sTexture = SDL_CreateTextureWithProperties(sRenderer, properties);
    SDL_DestroyProperties(properties);
    return sTexture != NULL && SDL_SetTextureBlendMode(sTexture, SDL_BLENDMODE_NONE) &&
           SDL_SetTextureScaleMode(sTexture, ScaleMode());
}

/* The same from the pixels in the memory. */
static bool UsePixels(const DisplayPicture *picture)
{
    static DisplayPicture small;
    bool isFine;

    if (picture->scale != 1 && (sHasCrt || sSettings.filter == FILTER_SMOOTH)) {
        Display_Shrink(picture, &small);
        picture = &small;
    }
    isFine = picture->scale > 1;
    if (sCardPicture != NULL || picture->width != sTextureWidth || picture->height != sTextureHeight || sTextureIsFine != isFine) {
        DropTexture();
        sTexture = SDL_CreateTexture(sRenderer, isFine ? SDL_PIXELFORMAT_XRGB8888 : SDL_PIXELFORMAT_RGB24,
                                     SDL_TEXTUREACCESS_STREAMING, picture->width, picture->height);
        if (sTexture == NULL || !SDL_SetTextureScaleMode(sTexture, ScaleMode())) {
            return false;
        }
        sTextureWidth = picture->width;
        sTextureHeight = picture->height;
        sTextureIsFine = isFine;
    }
    return isFine ? SDL_UpdateTexture(sTexture, NULL, picture->fine, picture->width * (int)sizeof(*picture->fine))
                  : SDL_UpdateTexture(sTexture, NULL, picture->pixels, sizeof(picture->pixels[0]));
}

/* 1 if the window can show the pixels of PICTURE. The last picture again (smooth_battle.h) has none. */
static bool HasPixels(const DisplayPicture *picture)
{
    return picture->scale == 1 || (picture->card != NULL ? sUsesCard : picture->fine != NULL);
}

/* The result is false if the host cannot draw now. A lost graphics device does this until SDL
   has a new one. */
static bool DrawPicture(void)
{
    static DisplayPicture game;
    const GpuDisplay *display = Gpu_GetDisplay();
    const DisplayPicture *picture;
    bool isShown;
    SDL_FRect place, screen;

    if (sUsesCard && FineCard_HasFailed()) {
        ReplaceRenderer();
    }
    picture = sPictureFunction != NULL ? sPictureFunction() : NULL;
    isShown = picture != NULL && picture->number != 0 && picture->number == sTextureNumber;
    if (picture != NULL && !isShown && !HasPixels(picture)) {
        picture = NULL;
    }
    if (picture == NULL) {
        Display_ReadWide(&game, sSides);
        picture = &game;
    }
    if (!SDL_SetRenderDrawColor(sRenderer, 0, 0, 0, 255) || !SDL_RenderClear(sRenderer)) {
        return false;
    }
    if (picture->width > 0 && picture->height > 0) {
        if (!isShown && !(picture->scale > 1 && picture->card != NULL ? UseCardPicture(picture) : UsePixels(picture))) {
            return false;
        }
        sTextureNumber = picture->number;
        /* A smaller range is a smaller picture on a television. It is in the center here. */
        place.w = (float)(display->right - display->left) * GPU_PICTURE_WIDTH / SCREEN_CLOCKS;
        place.w = place.w * (float)picture->width / (float)(picture->width - 2 * sSides * picture->scale);
        place.h = (float)(display->bottom - display->top);
        place.x = ((float)ScreenWidth() - place.w) / 2;
        place.y = (SCREEN_LINES - place.h) / 2;
        if (sHasCrt) {
            return DrawCrt(&place);
        }
        /* With no mix, a picture that is larger than the window would lose some of its columns and lines. */
        return SDL_GetRenderLogicalPresentationRect(sRenderer, &screen) &&
               SDL_SetTextureScaleMode(sTexture, (float)sTextureHeight * SCREEN_LINES > screen.h * place.h ? SDL_SCALEMODE_LINEAR
                                                                                                           : ScaleMode()) &&
               SDL_RenderTexture(sRenderer, sTexture, NULL, &place);
    }
    return true;
}

/* White letters with a black shadow, at the top left corner. An error has no effect on the game. */
static void DrawSpeedNote(void)
{
    const char *text = Clock_IsDouble() ? "2x speed" : "1x speed";

    if (sSpeedNote == 0) {
        return;
    }
    sSpeedNote--;
    SDL_SetRenderDrawColor(sRenderer, 0, 0, 0, 255);
    SDL_RenderDebugText(sRenderer, SPEED_NOTE_PLACE + 1, SPEED_NOTE_PLACE + 1, text);
    SDL_SetRenderDrawColor(sRenderer, 255, 255, 255, 255);
    SDL_RenderDebugText(sRenderer, SPEED_NOTE_PLACE, SPEED_NOTE_PLACE, text);
}

/* The line of --window-log for one vertical blank. The times are in nanoseconds of SDL_GetTicksNS. */
static struct {
    unsigned int pass;
    const char *image;
    Uint64 start;   /* the game gave the frame to the window */
    Uint64 draws, drawn, presented, waits, waited;
    double late;    /* the time after the vertical blank that this frame is for. Less than 0: in time */
    Uint64 end;     /* the game goes on */
} sTimes;

void Window_SetPass(unsigned int pass, const char *image)
{
    sTimes.pass = pass;
    sTimes.image = image;
}

void Window_SetLog(const char *path)
{
    sLog = fopen(path, "w");
    if (sLog == NULL) {
        Platform_Stop("The program cannot write the file %s.", path);
    }
    fputs("renderer,texture_width,texture_height,number,draw_ms,present_ms,pass,image,start_ms,game_ms,wait_ms,late_ms,shown_ms,refresh\n",
          sLog);
}

static void ShowPicture(void)
{
    sTimes.draws = SDL_GetTicksNS();
    if (DrawPicture()) {
        DrawSpeedNote();
        sFailures = 0;
    } else {
        sFailures++;
        if (sFailures == CARD_FAILURES && sUsesCard) {
            FineCard_Fail(SDL_GetError()); /* the next frame has another renderer */
        }
        Check(sFailures < MOST_FAILURES, "draw the picture");
        DropTexture();
    }
    /* This can fail while the window is not on the screen. The next frame draws all again. */
    SDL_FlushRenderer(sRenderer);
    sTimes.drawn = SDL_GetTicksNS();
    SDL_RenderPresent(sRenderer);
    sTimes.presented = SDL_GetTicksNS();
    CheckPresent(sTimes.presented - sTimes.drawn);
}

/* END is the end of the frame before, or 0. A frame with no picture (LeavesOutPicture) has no time for it. */
static void WriteTimes(Uint64 end)
{
    Refresh refresh;
    /* The number of the refresh before the present, and the part of the time to the next one */
    const bool hasRefresh = Refresh_Read(&refresh);

    fprintf(sLog, "%s,%d,%d,%u,%.3f,%.3f,%u,%s,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f\n", SDL_GetRendererName(sRenderer), sTextureWidth,
            sTextureHeight, sTextureNumber, (double)(sTimes.drawn - sTimes.draws) / 1e6,
            (double)(sTimes.presented - sTimes.drawn) / 1e6, sTimes.pass, sTimes.image != NULL ? sTimes.image : "",
            (double)sTimes.start / 1e6, end != 0 ? (double)(sTimes.start - end) / 1e6 : 0.0,
            (double)(sTimes.waited - sTimes.waits) / 1e6, sTimes.late / 1e6, (double)sTimes.presented / 1e6,
            hasRefresh ? (double)refresh.number + ((double)sTimes.presented - refresh.at) / refresh.time : 0.0);
}

static double FrameTime(void)
{
    return Clock_IsFastStep() ? sFrameTime / 2 : sFrameTime;
}

/* At double speed, two frames have the time of one refresh of a usual screen. */
static bool HasHalfRefreshes(void)
{
    return sSync == SYNC_VSYNC && FrameTime() < sRefreshTime * (1 - SCREEN_DIFFERENCE);
}

/* At double speed, a slow computer can need more time for a picture than the frame has. The window then leaves out this
   picture, but never two pictures one after the other. With VSync, it leaves out each second frame if the screen has no refresh
   for it. */
static bool LeavesOutPicture(void)
{
    sWasLeftOut = !sWasLeftOut && Clock_IsFastStep() &&
                  (HasHalfRefreshes() || (sNextFrame != 0 && (double)SDL_GetTicksNS() > sNextFrame));
    return sWasLeftOut;
}

/* Move the time of the next frame to its place between two refreshes. The clocks of the computer and of the screen are not the
   same, so this is necessary in each frame. */
static void FollowScreen(void)
{
    Refresh refresh;
    double away;

    /* This frame is not on the screen yet. If the last one was, and each second one is left out, the next one will be. */
    if (sSync != SYNC_VSYNC || (HasHalfRefreshes() && sWasLeftOut) || !Refresh_Read(&refresh)) {
        return;
    }
    away = (sNextFrame - refresh.at) / refresh.time - SCREEN_PLACE;
    away -= SDL_floor(away + 0.5);
    sNextFrame -= away * refresh.time * SCREEN_CORRECTS;
}

static void WaitForFrame(void)
{
    double now = (double)SDL_GetTicksNS();

    sTimes.waits = (Uint64)now;
    sTimes.late = sNextFrame == 0 ? 0 : now - sNextFrame;
    if (sNextFrame == 0 || now - sNextFrame > MOST_LATE_NANOSECONDS) {
        sNextFrame = now;
    }
    if (sNextFrame > now) {
        SDL_DelayPrecise((Uint64)(sNextFrame - now));
    }
    sNextFrame += FrameTime();
    FollowScreen();
    sTimes.waited = SDL_GetTicksNS();
}

static void AddPad(SDL_JoystickID id)
{
    int port;

    for (port = 0; port < CONTROLLER_PORTS; port++) {
        if (sPorts[port].pad == NULL) {
            SDL_Gamepad *pad = SDL_OpenGamepad(id);

            if (pad == NULL) {
                fprintf(stderr, "The program cannot use a controller: %s.\n", SDL_GetError());
                return;
            }
            SDL_zero(sPorts[port]);
            sPorts[port].pad = pad;
            if (port > 0) {
                Controller_Connect(port, CONTROLLER_DUALSHOCK);
            }
            return;
        }
    }
}

static void RemovePad(SDL_JoystickID id)
{
    int port;

    for (port = 0; port < CONTROLLER_PORTS; port++) {
        if (sPorts[port].pad != NULL && SDL_GetGamepadID(sPorts[port].pad) == id) {
            SDL_CloseGamepad(sPorts[port].pad);
            sPorts[port].pad = NULL;
            /* Port 1 keeps its controller, because the keyboard is still there. */
            if (port > 0) {
                Controller_Connect(port, CONTROLLER_NONE);
            }
        }
    }
}

/* The letters come in ReadText. */
static void ReadEntryKey(const SDL_KeyboardEvent *key)
{
    size_t length = strlen(sEntry);

    if (key->scancode == SDL_SCANCODE_BACKSPACE && length > 0) {
        sEntry[length - 1] = 0;
    } else if ((key->scancode == SDL_SCANCODE_RETURN || key->scancode == SDL_SCANCODE_KP_ENTER) && !key->repeat) {
        sEntryState = WINDOW_ENTRY_DONE;
    } else if (key->scancode == SDL_SCANCODE_ESCAPE && !key->repeat) {
        sEntryState = WINDOW_ENTRY_CANCELED;
    }
}

static void ReadText(const char *text)
{
    size_t length;

    if (sEntry == NULL || sEntryState != WINDOW_ENTRY_WAITS) {
        return;
    }
    for (length = strlen(sEntry); *text != 0 && length + 1 < sEntryRoom; text++) {
        if (*text >= ' ' && *text <= '~') {
            sEntry[length++] = *text;
            sEntry[length] = 0;
        }
    }
}

static void ChangeSpeed(void)
{
    if (sHasSpeedKey) {
        Clock_SetDouble(!Clock_IsDouble());
        sSpeedNote = SPEED_NOTE_FRAMES;
    }
}

static void ReadKey(const SDL_KeyboardEvent *key)
{
    int i;

    if (sEntry != NULL && key->down) {
        if (sEntryState == WINDOW_ENTRY_WAITS) {
            ReadEntryKey(key);
        }
        return;
    }
    if (key->scancode == SDL_SCANCODE_ESCAPE && key->down && !key->repeat && sEndsWithEscape) {
        exit(0);
    }
    if (key->scancode == SDL_SCANCODE_F11 && key->down && !key->repeat) {
        /* If the host has no full screen, the window stays as it is. */
        SDL_SetWindowFullscreen(sWindow, !(SDL_GetWindowFlags(sWindow) & SDL_WINDOW_FULLSCREEN));
    }
    if ((int)key->scancode == sSettings.keys[SETTINGS_2X_SPEED] && key->down && !key->repeat) {
        ChangeSpeed();
    }
    if (key->repeat) {
        return; /* a key that the player holds after an entry is not a button */
    }
    for (i = 0; i < SETTINGS_BUTTONS; i++) {
        if ((int)key->scancode == sSettings.keys[i]) {
            unsigned int button = gSettingsButtons[i].button;

            sHeldKeys = key->down ? sHeldKeys | button : sHeldKeys & ~button;
        }
    }
}

static void ReadEvents(void)
{
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_EVENT_QUIT:
            exit(0);
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP:
            ReadKey(&event.key);
            break;
        case SDL_EVENT_TEXT_INPUT:
            ReadText(event.text.text);
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            sHeldKeys = 0;
            break;
        case SDL_EVENT_GAMEPAD_ADDED:
            AddPad(event.gdevice.which);
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            RemovePad(event.gdevice.which);
            break;
        case SDL_EVENT_WINDOW_DISPLAY_CHANGED:
        case SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED:
        case SDL_EVENT_WINDOW_ENTER_FULLSCREEN:
        case SDL_EVENT_WINDOW_LEAVE_FULLSCREEN:
            UseScreen();
            break;
        case SDL_EVENT_RENDER_DEVICE_RESET: /* a new device, with no textures */
            DropTexture();
            break;
        case SDL_EVENT_RENDER_DEVICE_LOST:
            ReplaceRenderer();
            break;
        default:
            break;
        }
    }
}

static int IsHeld(SDL_Gamepad *pad, int input)
{
    switch (input) {
    case SETTINGS_NONE:
        return 0;
    case SETTINGS_PAD_LEFT_TRIGGER:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > TRIGGER_HELD;
    case SETTINGS_PAD_RIGHT_TRIGGER:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > TRIGGER_HELD;
    default:
        return SDL_GetGamepadButton(pad, (SDL_GamepadButton)input);
    }
}

static unsigned int ReadPad(SDL_Gamepad *pad)
{
    unsigned int buttons = 0;
    int i;

    for (i = 0; i < SETTINGS_BUTTONS; i++) {
        if (IsHeld(pad, sSettings.pads[i])) {
            buttons |= gSettingsButtons[i].button;
        }
    }
    return buttons;
}

static void ReadSpeedButton(HostPort *host)
{
    int isHeld = IsHeld(host->pad, sSettings.pads[SETTINGS_2X_SPEED]);

    if (isHeld && !host->holdsSpeed) {
        ChangeSpeed();
    }
    host->holdsSpeed = isHeld;
}

static void RunMotors(int port)
{
    HostPort *host = &sPorts[port];
    int small, large;

    Controller_GetMotors(port, &small, &large);
    host->frames++;
    if (small == host->small && large == host->large &&
        ((small == 0 && large == 0) || host->frames < RUMBLE_FRAMES)) {
        return;
    }
    /* A controller of the host can have no motors. Then this call has no effect. */
    SDL_RumbleGamepad(host->pad, (Uint16)(large * 0x101), small ? 0xFFFF : 0, RUMBLE_MILLISECONDS);
    host->small = small;
    host->large = large;
    host->frames = 0;
}

void Window_NextFrame(void)
{
    const Uint64 end = sTimes.end;
    int port;

    sTimes.start = sTimes.draws = sTimes.drawn = sTimes.presented = SDL_GetTicksNS();
    /* The game needs more time in some vertical blanks than in others. The mailbox has room for one picture only, so it must get
       the pictures at even times: after the wait. */
    if (sSync != SYNC_IMMEDIATE) {
        WaitForFrame();
    }
    if (!LeavesOutPicture()) {
        ShowPicture();
    }
    if (sSync == SYNC_IMMEDIATE) {
        WaitForFrame();
    }
    /* Read the buttons last: LIBPAD reads the ports immediately after this function. */
    ReadEvents();
    for (port = 0; port < CONTROLLER_PORTS && sHasControllers; port++) {
        unsigned int buttons = port == 0 ? sHeldKeys : 0;

        if (sPorts[port].pad != NULL) {
            buttons |= ReadPad(sPorts[port].pad);
            ReadSpeedButton(&sPorts[port]);
            RunMotors(port);
        }
        Controller_SetButtons(port, buttons);
    }
    sTimes.end = SDL_GetTicksNS();
    if (sLog != NULL) {
        WriteTimes(end);
    }
}
