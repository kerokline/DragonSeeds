/*
 * The page of the jukebox (jukebox.h): the list of the tracks, the track that plays, and the entry of a name.
 */
#include <stdio.h>
#include <stdlib.h>

#include "controller.h"
#include "frame_clock.h"
#include "jukebox.h"
#include "picture_text.h"
#include "tracks.h"
#include "window.h"

#define WIDTH 320
#define HEIGHT 240
#define MARGIN 10
#define LINE 11

#define LIST_TOP 30
#define LIST_ROWS 13
#define NAME_LEFT 24
#define PANEL_TOP 178

#define NONE (-1)

static const PictureColor sBright = { { 255, 240, 176 } }, sText = { { 235, 238, 245 } }, sQuiet = { { 160, 172, 196 } };
static const PictureColor sBack = { { 32, 38, 54 } }, sPanel = { { 46, 55, 77 } }, sChosen = { { 74, 90, 128 } };

static const char *const sKinds[TRACK_KINDS] = { "Places", "Battles", "Scenes and results" };

static const JukeboxGame *sGame;
static const GalleryGame *sLoop;
static int sTrack;          /* the selected one */
static int sPlays = NONE;   /* the one that plays */
static unsigned int sStart; /* the step of the clock when it started */
static int sTop;            /* the first row of the list on the page */
static int sIsNaming;
static char sEntry[TRACK_NAME_ROOM];

/* The list has a row for each kind, before its tracks. */
static int RowOf(int track)
{
    return track + (int)gTracks[track].kind + 1;
}

static void Stop(void)
{
    sGame->stop();
    sPlays = NONE;
}

static void Play(int track)
{
    Stop();
    (gTracks[track].is_stream ? sGame->play_stream : sGame->play_song)(gTracks[track].number);
    sPlays = track;
    sStart = Clock_StepCount();
}

/* Right: the first track of the next kind. Left: the first one of this kind, or of the kind before it. */
static void ChangeKind(int isNext)
{
    TrackKind kind = gTracks[sTrack].kind;

    if (isNext) {
        while (sTrack < TRACK_COUNT - 1 && gTracks[sTrack].kind == kind) {
            sTrack++;
        }
    } else if (sTrack > 0) {
        kind = gTracks[--sTrack].kind;
        while (sTrack > 0 && gTracks[sTrack - 1].kind == kind) {
            sTrack--;
        }
    }
}

static void UseButtons(void)
{
    GalleryButtons buttons;

    sLoop->read_buttons(&buttons);
    if (sIsNaming) {
        /* The keys go to the name, so this is the button of a controller. */
        WindowEntry entry = buttons.pressed & GALLERY_CIRCLE ? WINDOW_ENTRY_CANCELED : Window_Entry();

        if (entry != WINDOW_ENTRY_WAITS) {
            Window_StopEntry();
            sIsNaming = 0;
        }
        if (entry == WINDOW_ENTRY_DONE) {
            Tracks_SetName(sTrack, sEntry);
        }
        return;
    }
    if (buttons.pressed & GALLERY_CIRCLE) {
        exit(0);
    }
    if (buttons.repeat & GALLERY_UP) {
        sTrack = (sTrack + TRACK_COUNT - 1) % TRACK_COUNT;
    } else if (buttons.repeat & GALLERY_DOWN) {
        sTrack = (sTrack + 1) % TRACK_COUNT;
    } else if (buttons.repeat & (GALLERY_LEFT | GALLERY_RIGHT)) {
        ChangeKind((buttons.repeat & GALLERY_RIGHT) != 0);
    } else if (buttons.pressed & GALLERY_CROSS) {
        if (sPlays == sTrack) {
            Stop();
        } else {
            Play(sTrack);
        }
    } else if (buttons.pressed & GALLERY_TRIANGLE) {
        snprintf(sEntry, sizeof sEntry, "%s", Tracks_Name(sTrack));
        sIsNaming = Window_StartEntry(sEntry, sizeof sEntry);
    }
}

static void Frame(void)
{
    static int isReady;
    int row;

    if (!isReady) {
        sGame->start();
        isReady = 1;
    }
    UseButtons();
    if (sPlays != NONE && !sGame->goes_on(gTracks[sPlays].is_stream)) {
        Stop();
    }
    row = RowOf(sTrack);
    if (row - 1 < sTop) { /* the row before it can be the name of the kind */
        sTop = row - 1;
    } else if (row >= sTop + LIST_ROWS) {
        sTop = row - LIST_ROWS + 1;
    }
}

/* ---- The picture ---- */

static void Fill(DisplayPicture *picture, int x, int y, int w, int h, const PictureColor *color)
{
    int column, line, i;

    for (line = y; line < y + h; line++) {
        for (column = x; column < x + w; column++) {
            for (i = 0; i < 3; i++) {
                picture->pixels[line][column][i] = color->part[i];
            }
        }
    }
}

static void PutRight(DisplayPicture *picture, int y, const char *text, const PictureColor *color)
{
    PictureText_Put(picture, WIDTH - MARGIN - PictureText_Width(text, 1), y, 1, text, color);
}

static void DrawList(DisplayPicture *picture)
{
    int track;

    for (track = 0; track < TRACK_COUNT; track++) {
        const Track *of = &gTracks[track];
        int row = RowOf(track) - sTop, y = LIST_TOP + row * LINE;

        if ((track == 0 || of->kind != gTracks[track - 1].kind) && row >= 1 && row <= LIST_ROWS) {
            PictureText_Put(picture, MARGIN, y - LINE, 1, sKinds[of->kind], &sBright);
        }
        if (row < 0 || row >= LIST_ROWS) {
            continue;
        }
        if (track == sTrack) {
            Fill(picture, MARGIN - 4, y - 2, WIDTH - 2 * MARGIN + 8, LINE, &sChosen);
        }
        if (track == sPlays) {
            PictureText_Put(picture, MARGIN + 4, y, 1, ">", &sBright);
        }
        PictureText_Put(picture, NAME_LEFT, y, 1, Tracks_Name(track), track == sPlays ? &sBright : &sText);
        PutRight(picture, y, of->id, &sQuiet);
    }
}

static void DrawPanel(DisplayPicture *picture)
{
    char text[160];

    Fill(picture, 0, PANEL_TOP, WIDTH, HEIGHT - PANEL_TOP, &sPanel);
    if (sIsNaming) {
        snprintf(text, sizeof text, "New name for %s:", gTracks[sTrack].id);
        PictureText_Put(picture, MARGIN, PANEL_TOP + 6, 1, text, &sText);
        snprintf(text, sizeof text, "%s_", sEntry);
        PictureText_Put(picture, MARGIN, PANEL_TOP + 6 + LINE, 1, text, &sBright);
        PictureText_Put(picture, MARGIN, 216, 1, "Enter: keep this name    Escape: cancel", &sQuiet);
        PictureText_Put(picture, MARGIN, 216 + LINE, 1, "An empty name brings back the first name.", &sQuiet);
        return;
    }
    snprintf(text, sizeof text, "In the game: %s", gTracks[sTrack].where);
    PictureText_Put(picture, MARGIN, PANEL_TOP + 6, 1, text, &sText);
    if (sPlays == NONE) {
        PictureText_Put(picture, MARGIN, PANEL_TOP + 6 + LINE, 1, "No track plays.", &sQuiet);
    } else {
        const Track *of = &gTracks[sPlays];
        int seconds = (int)((unsigned long long)(Clock_StepCount() - sStart) * 1000 / CLOCK_FRAMES_IN_1000_SECONDS);

        snprintf(text, sizeof text, "Plays: %s", Tracks_Name(sPlays));
        PictureText_Put(picture, MARGIN, PANEL_TOP + 6 + LINE, 1, text, &sBright);
        if (of->kind == TRACK_SCENE) {
            snprintf(text, sizeof text, "%d:%02d of %d:%02d", seconds / 60, seconds % 60, of->seconds / 60, of->seconds % 60);
        } else {
            snprintf(text, sizeof text, "%d:%02d, repeats", seconds / 60, seconds % 60);
        }
        PutRight(picture, PANEL_TOP + 6 + LINE, text, &sText);
    }
    snprintf(text, sizeof text, "%s, %s: track    %s, %s: group    %s: %s", Window_ButtonLabel(BUTTON_UP),
             Window_ButtonLabel(BUTTON_DOWN), Window_ButtonLabel(BUTTON_LEFT), Window_ButtonLabel(BUTTON_RIGHT),
             Window_ButtonLabel(BUTTON_CROSS), sPlays == sTrack ? "stop" : "play");
    PictureText_Put(picture, MARGIN, 216, 1, text, &sQuiet);
    snprintf(text, sizeof text, "%s: change the name    %s: back", Window_ButtonLabel(BUTTON_TRIANGLE),
             Window_ButtonLabel(BUTTON_CIRCLE));
    PictureText_Put(picture, MARGIN, 216 + LINE, 1, text, &sQuiet);
}

const DisplayPicture *Jukebox_Picture(void)
{
    static DisplayPicture picture;

    if (sGame == NULL) {
        return NULL;
    }
    picture.width = WIDTH;
    picture.height = HEIGHT;
    picture.scale = 1;
    Fill(&picture, 0, 0, WIDTH, HEIGHT, &sBack);
    PictureText_Put(&picture, MARGIN, 8, 2, "Jukebox", &sBright);
    DrawList(&picture);
    DrawPanel(&picture);
    return &picture;
}

void Jukebox_StartView(const JukeboxGame *game, const GalleryGame *loop, const char *home)
{
    sGame = game;
    sLoop = loop;
    Tracks_LoadNames(home);
    Window_SetPictureFunction(Jukebox_Picture);
    Window_EndWithEscape();
    loop->take_over(Frame);
}
