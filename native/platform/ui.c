/* The widgets of the launcher (ui.h). */
#include "ui.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "platform.h"
#include "settings.h"
#include "ui_font.h"

#define LETTERS (UI_FONT_LAST - UI_FONT_FIRST + 2)
#define LETTER_BOX (LETTERS - 1)
#define LETTER_WIDTH 5 /* the widest one */
#define LETTER_GAP 1
#define DOTS "..."

#define BUTTON_HEIGHT 14
#define CHECK_SIZE 9
#define SLIDER_KNOB 5

#define MOST_WIDGETS 64
#define NAME_ROOM 48
#define PATH_ROOM 1024
#define SEEN_ROOM 8192

#define IDLE_MILLISECONDS 100
#define HOLD_MILLISECONDS 400  /* before a direction of a controller repeats */
#define REPEAT_MILLISECONDS 80
#define TRIGGER_DOWN 16000 /* of 32767 */
#define TRIGGER_UP 8000
#define COLOR(c) (c).r, (c).g, (c).b, 255

const UiColor gUiText = { 236, 232, 214 };
const UiColor gUiQuiet = { 158, 164, 170 };
const UiColor gUiAccent = { 255, 196, 84 };
const UiColor gUiError = { 255, 132, 108 };
static const UiColor sBox = { 34, 44, 62 }, sBoxSelected = { 62, 78, 106 }, sEdge = { 84, 98, 122 };

typedef struct {
    char name[NAME_ROOM];
    int x, y, w, h;
    int is_slider; /* the left and right keys change its value */
} Widget;

typedef enum { MOVE_NONE, MOVE_UP, MOVE_DOWN, MOVE_LEFT, MOVE_RIGHT } Move;

static SDL_Window *sWindow;
static SDL_Renderer *sRenderer;
static SDL_Texture *sLetters;
static int sWidths[LETTERS];
static int sHidden, sClosed;

/* The open list of Ui_Select. PICKED is the row that the player used, until its Ui_Select reads it, or -1. */
static struct {
    char name[NAME_ROOM];
    const char *const *labels;
    int count, value, x, y, w;
    int is_open, is_drawing, picked;
} sList = { .picked = -1 };

/* The widgets of the last frame, or of this frame up to now. */
static Widget sWidgets[MOST_WIDGETS];
static int sWidgetCount;
static char sFocus[NAME_ROOM];
static int sFocusWasDrawn;
static char sNextFocus[NAME_ROOM]; /* for the page that opens in the next frame */
static int sHasNextFocus;

/* What the player did in this frame. */
static Move sMove;
static int sUse, sBack;
static int sMouseMoved, sMouseUp;
static float sMouseX = -1, sMouseY = -1;
static char sMouseWidget[NAME_ROOM]; /* where the left button went down */
static int sMouseDown;

static int sCapture, sCaptureIsPad, sCaptured;
static UiCapture sCaptureState;
/* The direction that the player holds on a controller. A keyboard repeats its keys, and a controller does not. */
static struct {
    SDL_JoystickID pad;
    int button;
    Uint64 next; /* the time of the next move. 0: no direction */
} sHeld;
static int sTriggers[2]; /* 1 if it is down. The events have only its place. */

static struct {
    SDL_Mutex *lock; /* the host can give the answer in another thread */
    int is_open, has_answer;
    char path[PATH_ROOM], error[256];
} sPick;

static char sTestPress[NAME_ROOM];
static char sSeen[SEEN_ROOM]; /* the texts of the frame, one for each line */
static size_t sSeenLength;

static void Check(bool ok, const char *work)
{
    if (!ok) {
        Platform_Stop("The program cannot %s: %s.", work, SDL_GetError());
    }
}

/* ------------------------------------------------------------- the window */

/* One texture with all letters in one row. */
static void MakeLetters(void)
{
    static Uint32 pixels[UI_FONT_ROWS][LETTERS * LETTER_WIDTH];
    int letter, x, y;

    memset(pixels, 0, sizeof pixels);
    for (letter = 0; letter < LETTERS; letter++) {
        const char *p = sFontLetters[letter];

        sWidths[letter] = (int)strcspn(p, " ");
        for (x = y = 0; *p != 0; p++) {
            if (*p == ' ') {
                if (x != sWidths[letter]) {
                    break;
                }
                x = 0;
                y++;
                continue;
            }
            if (y >= UI_FONT_ROWS || x >= LETTER_WIDTH) {
                break;
            }
            pixels[y][letter * LETTER_WIDTH + x++] = *p == '1' ? 0xFFFFFFFF : 0;
        }
        if (*p != 0 || x != sWidths[letter] || (y != 6 && y != 8)) {
            Platform_Stop("The letter 0x%02X of the font is not correct. This is an error of the program.",
                          letter + UI_FONT_FIRST);
        }
    }
    sLetters = SDL_CreateTexture(sRenderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STATIC, LETTERS * LETTER_WIDTH,
                                 UI_FONT_ROWS);
    Check(sLetters != NULL && SDL_UpdateTexture(sLetters, NULL, pixels, sizeof pixels[0]) &&
              SDL_SetTextureBlendMode(sLetters, SDL_BLENDMODE_BLEND) &&
              SDL_SetTextureScaleMode(sLetters, SDL_SCALEMODE_PIXELART),
          "make the letters");
}

static void MakeRenderer(void)
{
    sRenderer = SDL_CreateRenderer(sWindow, sHidden ? SDL_SOFTWARE_RENDERER : NULL);
    Check(sRenderer != NULL && SDL_SetRenderLogicalPresentation(sRenderer, UI_WIDTH, UI_HEIGHT,
                                                                SDL_LOGICAL_PRESENTATION_LETTERBOX),
          "draw in the window");
    SDL_SetRenderVSync(sRenderer, 1); /* only to save time of the processor */
    MakeLetters();
}

/* The window has the size of the game window, or the largest one that the display has room for. */
static int WindowScale(void)
{
    SDL_Rect room;
    int scale = 4;

    if (sHidden || !SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &room)) {
        return sHidden ? 2 : 3;
    }
    while (scale > 1 && (UI_WIDTH * scale > room.w || UI_HEIGHT * scale + 40 > room.h)) {
        scale--;
    }
    return scale;
}

void Ui_Open(const char *title, int hidden)
{
    int scale;

    sHidden = hidden;
    SDL_SetMainReady();
    SDL_SetHint(SDL_HINT_APP_NAME, title);
    if (hidden) {
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
        /* A controller of this computer must not change a check. */
        SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "0");
    }
    Check(SDL_Init(SDL_INIT_VIDEO | (hidden ? 0 : SDL_INIT_GAMEPAD)), "start SDL");
    atexit(SDL_Quit);
    scale = WindowScale();
    sWindow = SDL_CreateWindow(title, UI_WIDTH * scale, UI_HEIGHT * scale,
                               SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY | (hidden ? SDL_WINDOW_HIDDEN : 0));
    Check(sWindow != NULL, "open the window");
    MakeRenderer();
    sPick.lock = SDL_CreateMutex();
    Check(sPick.lock != NULL, "start the file dialog");
}

void Ui_Close(void)
{
    SDL_DestroyTexture(sLetters);
    SDL_DestroyRenderer(sRenderer);
    SDL_DestroyWindow(sWindow);
    sLetters = NULL;
    sRenderer = NULL;
    sWindow = NULL;
}

void Ui_Show(int show)
{
    if (sHidden) {
        return;
    }
    if (show) {
        SDL_ShowWindow(sWindow);
        SDL_RaiseWindow(sWindow);
    } else {
        SDL_HideWindow(sWindow);
    }
}

void Ui_ErrorDialog(const char *title, const char *message)
{
    if (!sHidden) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title, message, sWindow);
    }
}

/* -------------------------------------------------------------- the events */

static void Capture(int input, int isPad)
{
    if (isPad != sCaptureIsPad) {
        sCaptureState = UI_CAPTURE_CANCELED;
    } else if (sCaptureState == UI_CAPTURE_WAITS) {
        sCaptured = input;
        sCaptureState = UI_CAPTURE_DONE;
    }
}

static void KeyDown(const SDL_KeyboardEvent *key)
{
    if (sCapture) {
        if (!key->repeat && key->scancode == SDL_SCANCODE_ESCAPE) {
            sCaptureState = UI_CAPTURE_CANCELED;
        } else if (!key->repeat) {
            Capture((int)key->scancode, 0);
        }
        return;
    }
    switch (key->scancode) {
    case SDL_SCANCODE_UP: sMove = MOVE_UP; break;
    case SDL_SCANCODE_DOWN: sMove = MOVE_DOWN; break;
    case SDL_SCANCODE_LEFT: sMove = MOVE_LEFT; break;
    case SDL_SCANCODE_RIGHT: sMove = MOVE_RIGHT; break;
    case SDL_SCANCODE_RETURN:
    case SDL_SCANCODE_KP_ENTER:
    case SDL_SCANCODE_SPACE: sUse |= !key->repeat; break;
    case SDL_SCANCODE_ESCAPE: sBack |= !key->repeat; break;
    default: break;
    }
}

static void PadDown(int button)
{
    if (sCapture) {
        Capture(button, 1);
        return;
    }
    switch (button) {
    case SDL_GAMEPAD_BUTTON_DPAD_UP: sMove = MOVE_UP; break;
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN: sMove = MOVE_DOWN; break;
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT: sMove = MOVE_LEFT; break;
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT: sMove = MOVE_RIGHT; break;
    case SDL_GAMEPAD_BUTTON_SOUTH: sUse = 1; break;
    case SDL_GAMEPAD_BUTTON_EAST: sBack = 1; break;
    default: break;
    }
}

static void RepeatHeld(void)
{
    if (sHeld.next == 0) {
        return;
    }
    if (sCapture || !SDL_GetGamepadButton(SDL_GetGamepadFromID(sHeld.pad), (SDL_GamepadButton)sHeld.button)) {
        sHeld.next = 0;
    } else if (sMove == MOVE_NONE && SDL_GetTicks() >= sHeld.next) {
        PadDown(sHeld.button);
        sHeld.next = SDL_GetTicks() + REPEAT_MILLISECONDS;
    }
}

static void Trigger(const SDL_GamepadAxisEvent *axis)
{
    int right = axis->axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;

    if (!right && axis->axis != SDL_GAMEPAD_AXIS_LEFT_TRIGGER) {
        return;
    }
    if (axis->value > TRIGGER_DOWN && !sTriggers[right]) {
        sTriggers[right] = 1;
        PadDown(right ? SETTINGS_PAD_RIGHT_TRIGGER : SETTINGS_PAD_LEFT_TRIGGER);
    } else if (axis->value < TRIGGER_UP) {
        sTriggers[right] = 0;
    }
}

static const Widget *WidgetAt(float x, float y)
{
    int i;

    for (i = 0; i < sWidgetCount; i++) {
        const Widget *w = &sWidgets[i];

        if (x >= w->x && x < w->x + w->w && y >= w->y && y < w->y + w->h) {
            return w;
        }
    }
    return NULL;
}

static void SetName(char *to, const char *name)
{
    snprintf(to, NAME_ROOM, "%s", name);
}

static void ReadEvent(SDL_Event *event)
{
    const Widget *widget;

    SDL_ConvertEventToRenderCoordinates(sRenderer, event);
    switch (event->type) {
    case SDL_EVENT_QUIT:
        sClosed = 1;
        break;
    case SDL_EVENT_KEY_DOWN:
        KeyDown(&event->key);
        break;
    case SDL_EVENT_GAMEPAD_ADDED:
        if (SDL_OpenGamepad(event->gdevice.which) == NULL) {
            fprintf(stderr, "The program cannot use a controller: %s.\n", SDL_GetError());
        }
        break;
    case SDL_EVENT_GAMEPAD_REMOVED:
        SDL_CloseGamepad(SDL_GetGamepadFromID(event->gdevice.which));
        break;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        PadDown(event->gbutton.button);
        if (event->gbutton.button >= SDL_GAMEPAD_BUTTON_DPAD_UP && event->gbutton.button <= SDL_GAMEPAD_BUTTON_DPAD_RIGHT) {
            sHeld.pad = event->gbutton.which;
            sHeld.button = event->gbutton.button;
            sHeld.next = SDL_GetTicks() + HOLD_MILLISECONDS;
        }
        break;
    case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        Trigger(&event->gaxis);
        break;
    case SDL_EVENT_MOUSE_MOTION:
        sMouseX = event->motion.x;
        sMouseY = event->motion.y;
        sMouseMoved = 1;
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP:
        if (event->button.button != SDL_BUTTON_LEFT) {
            break;
        }
        sMouseX = event->button.x;
        sMouseY = event->button.y;
        widget = WidgetAt(sMouseX, sMouseY);
        if (event->button.down) {
            SetName(sMouseWidget, widget != NULL ? widget->name : "");
            sMouseDown = 1;
            sMouseMoved = 1;
        } else {
            sMouseUp = 1;
            sMouseDown = 0;
        }
        break;
    case SDL_EVENT_RENDER_DEVICE_RESET:
    case SDL_EVENT_RENDER_DEVICE_LOST:
        /* The new device has no textures. */
        SDL_DestroyTexture(sLetters);
        SDL_DestroyRenderer(sRenderer);
        MakeRenderer();
        break;
    default:
        break;
    }
}

/* The nearest widget in the direction of the move. A place to the side counts more, so the
   selection stays in its row or its column if it can. */
static void MoveFocus(void)
{
    const Widget *from = NULL, *best = NULL;
    int i, bestCost = 0;

    for (i = 0; i < sWidgetCount; i++) {
        if (strcmp(sWidgets[i].name, sFocus) == 0) {
            from = &sWidgets[i];
        }
    }
    if (from == NULL || (from->is_slider && (sMove == MOVE_LEFT || sMove == MOVE_RIGHT))) {
        return;
    }
    for (i = 0; i < sWidgetCount; i++) {
        const Widget *to = &sWidgets[i];
        int dx = (2 * to->x + to->w) - (2 * from->x + from->w), dy = (2 * to->y + to->h) - (2 * from->y + from->h);
        int isAcross = sMove == MOVE_LEFT || sMove == MOVE_RIGHT;
        int forward = sMove == MOVE_LEFT ? -dx : sMove == MOVE_RIGHT ? dx : sMove == MOVE_UP ? -dy : dy;
        int side = abs(isAcross ? dy : dx), cost;

        /* Two widgets of one row must not be above each other, and the same for a column. */
        if (forward <= 0 || (isAcross ? to->x < from->x + from->w && from->x < to->x + to->w
                                      : to->y < from->y + from->h && from->y < to->y + to->h)) {
            continue;
        }
        cost = forward + side * (isAcross ? 8 : 1);
        if (best == NULL || cost < bestCost) {
            best = to;
            bestCost = cost;
        }
    }
    if (best != NULL) {
        SetName(sFocus, best->name);
    }
}

int Ui_FrameBegin(void)
{
    SDL_Event event;
    const Widget *widget;

    sMove = MOVE_NONE;
    sUse = sBack = sMouseMoved = sMouseUp = 0;
    if (SDL_WaitEventTimeout(&event, sHidden ? 1 : sHeld.next != 0 ? REPEAT_MILLISECONDS / 2 : IDLE_MILLISECONDS)) {
        do {
            ReadEvent(&event);
            /* One move or one use for each frame, so that a fast player loses none. */
        } while (sMove == MOVE_NONE && !sUse && !sBack && !sMouseUp && SDL_PollEvent(&event));
    }
    RepeatHeld();
    /* While the button is down, the selection stays: the mouse can leave a slider that it moves. */
    if (sMouseMoved && (widget = WidgetAt(sMouseX, sMouseY)) != NULL &&
        (!sMouseDown || strcmp(widget->name, sMouseWidget) == 0)) {
        SetName(sFocus, widget->name);
    }
    if (sMove != MOVE_NONE) {
        MoveFocus();
    }
    sWidgetCount = 0;
    sFocusWasDrawn = 0;
    sSeenLength = 0;
    sSeen[0] = 0;
    /* A failure here comes back at the end of the frame, or as a lost device. */
    SDL_SetRenderDrawColor(sRenderer, 0, 0, 0, 255);
    SDL_RenderClear(sRenderer);
    return !sClosed;
}

static void DrawList(void);

void Ui_FrameEnd(void)
{
    if (sList.is_open) {
        sList.is_drawing = 1;
        DrawList();
        sList.is_drawing = 0;
    }
    if (sHasNextFocus) {
        SetName(sFocus, sNextFocus);
        sHasNextFocus = 0;
    } else if (!sFocusWasDrawn && sWidgetCount > 0) {
        SetName(sFocus, sWidgets[0].name);
    }
    if (sMouseUp) {
        sMouseWidget[0] = 0;
    }
    /* This can fail while the window is not on the screen. The next frame draws all again. */
    if (!sHidden) {
        SDL_RenderPresent(sRenderer);
    }
}

int Ui_Back(void)
{
    return sBack && !sList.is_open;
}

void Ui_NewPage(const char *widget)
{
    SetName(sNextFocus, widget != NULL ? widget : "");
    sHasNextFocus = 1;
    sMouseWidget[0] = 0;
    sList.is_open = 0;
    sList.picked = -1;
}

/* ------------------------------------------------------------- the picture */

static void Saw(const char *text)
{
    int length = snprintf(sSeen + sSeenLength, sizeof sSeen - sSeenLength, "%s\n", text);

    if (sHidden && sSeenLength + (size_t)length >= sizeof sSeen) {
        Platform_Stop("The page has more text than the check has room for.");
    }
    if (sSeenLength + (size_t)length < sizeof sSeen) {
        sSeenLength += (size_t)length;
    }
}

void Ui_Fill(int x, int y, int w, int h, UiColor color)
{
    SDL_FRect place = { (float)x, (float)y, (float)w, (float)h };

    SDL_SetRenderDrawColor(sRenderer, COLOR(color));
    SDL_RenderFillRect(sRenderer, &place);
}

static void Frame(int x, int y, int w, int h, UiColor color)
{
    Ui_Fill(x, y, w, 1, color);
    Ui_Fill(x, y + h - 1, w, 1, color);
    Ui_Fill(x, y, 1, h, color);
    Ui_Fill(x + w - 1, y, 1, h, color);
}

/* The number of the next letter, or -1 at the end of the text. */
static int NextLetter(const char **text)
{
    Uint32 code = SDL_StepUTF8(text, NULL);

    if (code == 0) {
        return -1;
    }
    return code >= UI_FONT_FIRST && code <= UI_FONT_LAST ? (int)code - UI_FONT_FIRST : LETTER_BOX;
}

/* The width of the text from START to END. END can be null: then it is the whole text. */
static int WidthTo(const char *start, const char *end)
{
    int letter, width = 0;

    while ((end == NULL || start < end) && (letter = NextLetter(&start)) >= 0) {
        width += sWidths[letter] + LETTER_GAP;
    }
    return width > 0 ? width - LETTER_GAP : 0;
}

int Ui_TextWidth(const char *text)
{
    return WidthTo(text, NULL);
}

/* The rows FIRST to FIRST + ROWS - 1 of each letter up to END. */
static void DrawRows(int x, int y, int scale, const char *text, const char *end, int first, int rows, UiColor color)
{
    int letter;

    SDL_SetTextureColorMod(sLetters, color.r, color.g, color.b);
    while ((end == NULL || text < end) && (letter = NextLetter(&text)) >= 0) {
        SDL_FRect from = { (float)(letter * LETTER_WIDTH), (float)first, (float)sWidths[letter], (float)rows };
        SDL_FRect to = { (float)x, (float)(y + first * scale), (float)(sWidths[letter] * scale), (float)(rows * scale) };

        SDL_RenderTexture(sRenderer, sLetters, &from, &to);
        x += (sWidths[letter] + LETTER_GAP) * scale;
    }
}

static void DrawText(int x, int y, const char *text, const char *end, UiColor color)
{
    static const UiColor shadow = { 8, 10, 18 };

    DrawRows(x + 1, y + 1, 1, text, end, 0, UI_FONT_ROWS, shadow);
    DrawRows(x, y, 1, text, end, 0, UI_FONT_ROWS, color);
}

/* The end of the longest part from START that is not wider than WIDTH. */
static const char *Fit(const char *start, int width)
{
    const char *end = start, *next = start;

    while (NextLetter(&next) >= 0 && WidthTo(start, next) <= width) {
        end = next;
    }
    return end;
}

void Ui_Text(int x, int y, int width, const char *text, UiColor color)
{
    Saw(text);
    if (width == 0 || Ui_TextWidth(text) <= width) {
        DrawText(x, y, text, NULL, color);
    } else {
        const char *end = Fit(text, width - Ui_TextWidth(DOTS) - LETTER_GAP);

        DrawText(x, y, text, end, color);
        DrawText(x + WidthTo(text, end) + LETTER_GAP, y, DOTS, NULL, color);
    }
}

void Ui_TextCenter(int y, const char *text, UiColor color)
{
    int width = Ui_TextWidth(text), most = UI_WIDTH - 20;

    Ui_Text((UI_WIDTH - (width < most ? width : most)) / 2, y, most, text, color);
}

int Ui_TextLines(int x, int y, int width, const char *text, UiColor color)
{
    Saw(text);
    while (*text != 0) {
        size_t line = strcspn(text, "\n");
        const char *end = Fit(text, width), *cut;

        if (end >= text + line) {
            end = text + line;
        } else {
            for (cut = end; cut > text && *cut != ' '; cut--) {
            }
            if (cut > text) { /* a word that is too long is cut */
                end = cut;
            } else if (end == text) {
                NextLetter(&end); /* always go on */
            }
        }
        DrawText(x, y, text, end, color);
        y += UI_LINE;
        text = end;
        if (*text == '\n') {
            text++;
        } else {
            text += strspn(text, " ");
        }
    }
    return y;
}

static unsigned char Between(int from, int to, int part, int all)
{
    return (unsigned char)(from + (to - from) * part / all);
}

void Ui_Banner(int y, int scale, const char *text, UiColor top, UiColor bottom)
{
    static const UiColor shadow = { 10, 8, 20 };
    int row, x = (UI_WIDTH - Ui_TextWidth(text) * scale) / 2;

    Saw(text);
    DrawRows(x + scale / 2 + 1, y + scale / 2 + 1, scale, text, NULL, 0, UI_FONT_ROWS, shadow);
    for (row = 0; row < 7; row++) {
        UiColor color = { Between(top.r, bottom.r, row, 6), Between(top.g, bottom.g, row, 6),
                          Between(top.b, bottom.b, row, 6) };

        DrawRows(x, y, scale, text, NULL, row, 1, color);
    }
}

void Ui_Progress(int x, int y, int w, double part)
{
    part = part < 0 ? 0 : part > 1 ? 1 : part;
    Ui_Fill(x, y, w, 10, sBox);
    Ui_Fill(x + 2, y + 2, (int)((w - 4) * part), 6, gUiAccent);
    Frame(x, y, w, 10, sEdge);
}

/* ------------------------------------------------------------- the widgets */

/* The result is 1 if the player uses the widget now. */
static int AddWidget(const char *name, int x, int y, int w, int h, int *isSelected)
{
    Widget *widget = &sWidgets[sWidgetCount];
    int i, isUsed;

    if (sList.is_open && !sList.is_drawing) {
        *isSelected = 0;
        return 0;
    }
    if (sWidgetCount == MOST_WIDGETS || strlen(name) >= NAME_ROOM) {
        Platform_Stop("The page has too many widgets, or the name \"%s\" is too long. This is an error of the program.",
                      name);
    }
    for (i = 0; i < sWidgetCount; i++) {
        if (strcmp(sWidgets[i].name, name) == 0) {
            Platform_Stop("The page has two widgets with the name \"%s\". This is an error of the program.", name);
        }
    }
    SetName(widget->name, name);
    widget->x = x;
    widget->y = y;
    widget->w = w;
    widget->h = h;
    widget->is_slider = 0;
    sWidgetCount++;
    if (sFocus[0] == 0) {
        SetName(sFocus, name);
    }
    *isSelected = strcmp(sFocus, name) == 0;
    sFocusWasDrawn |= *isSelected;
    isUsed = *isSelected && sUse;
    if (sMouseUp && strcmp(sMouseWidget, name) == 0 && WidgetAt(sMouseX, sMouseY) == widget) {
        isUsed = 1;
    }
    if (strcmp(sTestPress, name) == 0) {
        sTestPress[0] = 0;
        isUsed = 1;
    }
    if (isUsed) {
        sUse = 0; /* the next page of this frame must not get it too */
        sMouseUp = 0;
    }
    return isUsed;
}

int Ui_Button(const char *name, const char *label, int x, int y, int w)
{
    int isSelected, isUsed = AddWidget(name, x, y, w, BUTTON_HEIGHT, &isSelected), width = Ui_TextWidth(label);
    int isDown = isSelected && sMouseDown && strcmp(sMouseWidget, name) == 0;

    Ui_Fill(x, y, w, BUTTON_HEIGHT, isSelected ? sBoxSelected : sBox);
    Frame(x, y, w, BUTTON_HEIGHT, isSelected ? gUiAccent : sEdge);
    if (width > w - 6) {
        width = w - 6;
    }
    Ui_Text(x + (w - width) / 2, y + 4 + isDown, w - 6, label, isSelected ? gUiAccent : gUiText);
    return isUsed;
}

/* The button of a list, with an arrow that shows that it opens the list, or closes it. */
static int ListButton(const char *name, const char *label, int x, int y, int w, int isOpen)
{
    int isUsed = Ui_Button(name, label, x, y, w), row;

    for (row = 0; row < 3; row++) {
        int half = isOpen ? row : 2 - row;

        Ui_Fill(x + w - 9 - half, y + 6 + row, 2 * half + 1, 1, gUiAccent);
    }
    return isUsed;
}

static void CloseList(void)
{
    sList.is_open = 0;
    SetName(sFocus, sList.name);
}

/* Draw the open list over the page. From here, only its button and its rows are widgets. */
static void DrawList(void)
{
    /* The rows must not cover each other: MoveFocus would not go from one to the next. */
    const int step = BUTTON_HEIGHT, high = sList.count * step;
    int below = sList.y + BUTTON_HEIGHT + 1, i;
    int y = below + high <= UI_HEIGHT ? below : sList.y - 1 - high;

    sWidgetCount = 0;
    sFocusWasDrawn = 0;
    if (ListButton(sList.name, sList.labels[sList.value], sList.x, sList.y, sList.w, 1)) {
        CloseList();
        return;
    }
    for (i = 0; i < sList.count; i++) {
        if (Ui_Button(sList.labels[i], sList.labels[i], sList.x, y + i * step, sList.w)) {
            sList.picked = i;
            CloseList();
            return;
        }
    }
    if (sBack || (sMouseUp && sMouseWidget[0] == 0 && WidgetAt(sMouseX, sMouseY) == NULL)) {
        CloseList();
    }
}

int Ui_Select(const char *name, const char *const *labels, int count, int x, int y, int w, int *value)
{
    int isChanged = 0;

    if (sList.picked >= 0 && strcmp(sList.name, name) == 0) {
        isChanged = sList.picked != *value;
        *value = sList.picked;
        sList.picked = -1;
    }
    if (ListButton(name, labels[*value], x, y, w, 0)) {
        SetName(sList.name, name);
        sList.labels = labels;
        sList.count = count;
        sList.value = *value;
        sList.x = x;
        sList.y = y;
        sList.w = w;
        sList.is_open = 1; /* Ui_FrameEnd draws it */
        SetName(sFocus, labels[*value]);
    }
    return isChanged;
}

int Ui_Tab(const char *name, int x, int y, int w, int isOpen)
{
    int isUsed = Ui_Button(name, name, x, y, w);

    if (isOpen) {
        Ui_Fill(x, y + BUTTON_HEIGHT + 1, w, 2, gUiAccent);
    }
    return isUsed;
}

int Ui_Slider(const char *name, const char *text, int x, int y, int w, int least, int most, int step, int *value)
{
    int isMouse = (sMouseDown || sMouseUp) && strcmp(sMouseWidget, name) == 0, isDone = isMouse && sMouseUp;
    int room = w - SLIDER_KNOB, isSelected, next = *value, at;

    AddWidget(name, x, y, w, CHECK_SIZE, &isSelected);
    if (!sList.is_open) {
        sWidgets[sWidgetCount - 1].is_slider = 1;
    }
    if (isMouse) {
        float part = SDL_clamp((sMouseX - (float)x - SLIDER_KNOB / 2.0f) / (float)room, 0.0f, 1.0f);

        next = least + (int)(part * (float)(most - least) / (float)step + 0.5f) * step;
    } else if (isSelected && (sMove == MOVE_LEFT || sMove == MOVE_RIGHT)) {
        next += sMove == MOVE_LEFT ? -step : step;
        next = SDL_clamp(next, least, most);
        isDone = next != *value;
    }
    *value = next;
    at = x + room * (next - least) / (most - least);
    Ui_Fill(x, y + 3, w, 3, sEdge);
    Ui_Fill(x, y + 3, at - x, 3, gUiAccent);
    Ui_Fill(at, y, SLIDER_KNOB, CHECK_SIZE, isSelected ? gUiAccent : gUiText);
    Ui_Text(x + w + 8, y + 1, 0, text, isSelected ? gUiAccent : gUiText);
    return isDone;
}

int Ui_Check(const char *name, int x, int y, int *on)
{
    int isSelected, isUsed = AddWidget(name, x, y, CHECK_SIZE + 6 + Ui_TextWidth(name), CHECK_SIZE, &isSelected);

    if (isUsed) {
        *on = !*on;
    }
    Ui_Fill(x, y, CHECK_SIZE, CHECK_SIZE, isSelected ? sBoxSelected : sBox);
    Frame(x, y, CHECK_SIZE, CHECK_SIZE, isSelected ? gUiAccent : sEdge);
    if (*on) {
        Ui_Fill(x + 2, y + 2, CHECK_SIZE - 4, CHECK_SIZE - 4, gUiAccent);
    }
    Ui_Text(x + CHECK_SIZE + 6, y + 1, 0, name, isSelected ? gUiAccent : gUiText);
    return isUsed;
}

/* ----------------------------------------------- the next key or button */

void Ui_StartCapture(int isPad)
{
    sCapture = 1;
    sCaptureIsPad = isPad;
    sCaptureState = UI_CAPTURE_WAITS;
}

void Ui_StopCapture(void)
{
    sCapture = 0;
}

UiCapture Ui_Captured(int *input)
{
    UiCapture state = sCaptureState;

    if (state == UI_CAPTURE_DONE) {
        *input = sCaptured;
        sCaptureState = UI_CAPTURE_WAITS;
    }
    return state;
}

/* -------------------------------------------------------- the file dialog */

static void SDLCALL PickAnswer(void *user, const char *const *files, int filter)
{
    const char *path = files != NULL && files[0] != NULL ? files[0] : "";
    SDL_Event wake;

    (void)user;
    (void)filter;
    SDL_LockMutex(sPick.lock);
    sPick.error[0] = 0;
    if (files == NULL) {
        snprintf(sPick.error, sizeof sPick.error, "The program cannot show the file dialog: %s.", SDL_GetError());
    } else if (strlen(path) >= sizeof sPick.path) {
        snprintf(sPick.error, sizeof sPick.error, "The name of the file is too long.");
        path = "";
    }
    snprintf(sPick.path, sizeof sPick.path, "%s", path);
    sPick.has_answer = 1;
    SDL_UnlockMutex(sPick.lock);
    SDL_zero(wake);
    wake.type = SDL_EVENT_USER;
    SDL_PushEvent(&wake);
}

void Ui_PickDisc(void)
{
    static const SDL_DialogFileFilter filters[] = { { "Disc files (.cue, .bin)", "cue;bin" }, { "All files", "*" } };

    if (sPick.is_open) {
        return;
    }
    sPick.is_open = 1;
    if (!sHidden) {
        SDL_ShowOpenFileDialog(PickAnswer, NULL, sWindow, filters, 2, NULL, false);
    }
}

int Ui_Picked(char *path, size_t room, char *error, size_t errorRoom)
{
    int hasAnswer;

    SDL_LockMutex(sPick.lock);
    hasAnswer = sPick.has_answer;
    if (hasAnswer) {
        snprintf(path, room, "%s", sPick.path);
        snprintf(error, errorRoom, "%s", sPick.error);
        sPick.has_answer = 0;
        sPick.is_open = 0;
    }
    SDL_UnlockMutex(sPick.lock);
    return hasAnswer;
}

/* --------------------------------------------------------------- the check */

void Ui_TestPress(const char *widget)
{
    SetName(sTestPress, widget);
}

int Ui_TestPressWaits(void)
{
    return sTestPress[0] != 0;
}

int Ui_TestKey(const char *key)
{
    SDL_Event event;
    SDL_Scancode code = SDL_GetScancodeFromName(key);

    if (code == SDL_SCANCODE_UNKNOWN) {
        return 0;
    }
    SDL_zero(event);
    event.type = SDL_EVENT_KEY_DOWN;
    event.key.scancode = code;
    event.key.down = true;
    Check(SDL_PushEvent(&event), "press a key");
    return 1;
}

int Ui_TestPad(int button)
{
    SDL_Event event;

    SDL_zero(event);
    if (button == SETTINGS_PAD_LEFT_TRIGGER || button == SETTINGS_PAD_RIGHT_TRIGGER) {
        event.type = SDL_EVENT_GAMEPAD_AXIS_MOTION;
        event.gaxis.axis =
            button == SETTINGS_PAD_LEFT_TRIGGER ? SDL_GAMEPAD_AXIS_LEFT_TRIGGER : SDL_GAMEPAD_AXIS_RIGHT_TRIGGER;
        event.gaxis.value = SDL_JOYSTICK_AXIS_MAX;
        Check(SDL_PushEvent(&event), "press a button");
        event.gaxis.value = 0;
    } else {
        event.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN;
        event.gbutton.button = (Uint8)button;
        event.gbutton.down = true;
    }
    Check(SDL_PushEvent(&event), "press a button");
    return 1;
}

void Ui_TestClick(int x, int y)
{
    SDL_Event event;
    float windowX, windowY;

    Check(SDL_RenderCoordinatesToWindow(sRenderer, (float)x, (float)y, &windowX, &windowY), "find the place");
    SDL_zero(event);
    event.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    event.button.windowID = SDL_GetWindowID(sWindow);
    event.button.button = SDL_BUTTON_LEFT;
    event.button.down = true;
    event.button.x = windowX;
    event.button.y = windowY;
    Check(SDL_PushEvent(&event), "click");
    event.type = SDL_EVENT_MOUSE_BUTTON_UP;
    event.button.down = false;
    Check(SDL_PushEvent(&event), "click");
}

void Ui_TestPick(const char *path)
{
    const char *files[2] = { path, NULL };

    if (*path == 0) {
        files[0] = NULL;
    }
    PickAnswer(NULL, files, 0);
}

int Ui_TestPicking(void)
{
    return sPick.is_open;
}

int Ui_TestSaw(const char *text)
{
    return strstr(sSeen, text) != NULL;
}

const char *Ui_TestFocus(void)
{
    return sFocus;
}

void Ui_TestShot(const char *path)
{
    SDL_Surface *picture = SDL_RenderReadPixels(sRenderer, NULL);

    Check(picture != NULL && SDL_SavePNG(picture, path), "write the picture");
    SDL_DestroySurface(picture);
}

void Ui_TestPrint(void)
{
    fputs(sSeen, stdout);
}
