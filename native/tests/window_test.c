/*
 * The test of the window (window.h). It needs no screen and no controller: SDL has a video
 * driver with no output, and a controller that the program makes itself.
 *
 *   window-test state     the picture, the keys, two controllers, the motors, the time
 *   window-test wide 16:9 the picture with more columns at each side, or 16:10, or 21:9
 *   window-test whole     the picture with only whole multiples
 *   window-test full      the picture with the full height of the window
 *   window-test drag      the rule for the size of the window during a drag (window_drag.h)
 *   window-test drag-steps    Windows only: a real window gets the message of a drag, with only whole multiples
 *   window-test drag-shape    the same without them
 *   window-test smooth    the picture with the smooth filter
 *   window-test crt       the CRT filter. The exit code is 77 if this computer cannot use it
 *   window-test crt-options  the same, with other options of the filter
 *   window-test card vulkan          fine pictures on the graphics card (fine_card.h), or direct3d12. The exit code is 77 if
 *                                    this computer cannot draw them
 *   window-test card-smooth vulkan   the same with the smooth filter
 *   window-test card-crt vulkan      the same with the CRT filter
 *   window-test no-crt    a computer that cannot use the CRT filter: the sharp picture
 *   window-test speed     the key F1 and the double speed
 *   window-test sync vsync   the times with a screen sync: vsync, mailbox or immediate
 *   window-test entry     a text that the player writes with the keyboard
 *   window-test stop      Platform_Stop with a window: the message goes to stderr too
 *   window-test close     the program ends with the code 0 when the player closes the window
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "controller.h"
#include "fine_card.h"
#include "frame_clock.h"
#include "gpu.h"
#include "platform.h"
#include "settings.h"
#include "wide_select.h"
#include "window.h"
#include "window_drag.h"

#ifdef _WIN32
#include <windows.h>
#endif

static int sErrors;

/* fine_card.c uses it in the thread of the renderer. */
void Renderer_Stop(const char *format, ...)
{
    printf("ERROR: %s\n", format);
    exit(1);
}
static int sLow, sHigh; /* the motors of the last controller that the program made */

static void Check(const char *name, unsigned int is, unsigned int must)
{
    if (is != must) {
        printf("ERROR: %s is %x, and it must be %x.\n", name, is, must);
        sErrors++;
    }
}

/* The buttons that the PS1 reads from a port. 0xFFFFFFFF: no controller. */
static unsigned int Held(int port, int smallMotor)
{
    unsigned char parameters[CONTROLLER_PARAMETERS] = { 0 };
    unsigned char answer[CONTROLLER_ANSWER];

    if (smallMotor) {
        parameters[0] = 0x40;
        parameters[1] = 1;
    }
    if (Controller_Exchange(port, 0x42, parameters, answer) != 4) {
        return 0xFFFFFFFF;
    }
    return ~(answer[2] | (unsigned int)answer[3] << 8) & 0xFFFF;
}

static void SendKey(SDL_Scancode code, bool down)
{
    SDL_Event event;

    SDL_zero(event);
    event.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
    event.key.scancode = code;
    event.key.down = down;
    SDL_PushEvent(&event);
}

static bool SDLCALL Rumble(void *data, Uint16 low, Uint16 high)
{
    (void)data;
    sLow = low;
    sHigh = high;
    return true;
}

static SDL_Joystick *AddController(void)
{
    SDL_VirtualJoystickDesc description;
    SDL_Joystick *joystick;

    SDL_INIT_INTERFACE(&description);
    description.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    description.naxes = SDL_GAMEPAD_AXIS_COUNT;
    description.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    description.Rumble = Rumble;
    joystick = SDL_OpenJoystick(SDL_AttachVirtualJoystick(&description));
    if (joystick == NULL) {
        printf("ERROR: the test cannot make a controller: %s.\n", SDL_GetError());
        exit(1);
    }
    SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, SDL_JOYSTICK_AXIS_MIN);
    SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, SDL_JOYSTICK_AXIS_MIN);
    return joystick;
}

static void RemoveController(SDL_Joystick *joystick)
{
    SDL_JoystickID id = SDL_GetJoystickID(joystick);

    SDL_CloseJoystick(joystick);
    SDL_DetachVirtualJoystick(id);
}

/* The color of the window at a place in parts of 100. */
static unsigned int ColorAt(int x, int y)
{
    SDL_Window **windows = SDL_GetWindows(NULL);
    SDL_Renderer *renderer = SDL_GetRenderer(windows[0]);
    SDL_Surface *surface = SDL_RenderReadPixels(renderer, NULL);
    Uint8 r = 1, g = 1, b = 1, a;

    if (surface == NULL ||
        !SDL_ReadSurfacePixel(surface, surface->w * x / 100, surface->h * y / 100, &r, &g, &b, &a)) {
        printf("ERROR: the test cannot read the window: %s.\n", SDL_GetError());
        sErrors++;
    }
    SDL_DestroySurface(surface);
    SDL_free(windows);
    return (unsigned int)r << 16 | (unsigned int)g << 8 | b;
}

static void CheckPicture(void)
{
    int x, y;

    /* A picture of 320 by 240 at 0, 0: red on the left, and blue on the right. */
    for (y = 0; y < 240; y++) {
        for (x = 0; x < 320; x++) {
            gGpuVram[y][x] = x < 160 ? 0x001F : 0x7C00;
        }
    }
    Gpu_Control(0x05000000);
    Gpu_Control(0x06000000 | 0x260 | (0x260 + 2560) << 12);
    Gpu_Control(0x07000000 | 0x10 | (0x10 + 240) << 10);
    Gpu_Control(0x08000001);
    Window_NextFrame();
    Check("the picture when the display is off", ColorAt(25, 50), 0);
    Gpu_Control(0x03000000);
    Window_NextFrame();
    Check("the left side of the picture", ColorAt(25, 50), 0xFF0000);
    Check("the right side of the picture", ColorAt(75, 50), 0x0000FF);
    Check("the top of the picture", ColorAt(25, 1), 0xFF0000);
    /* Half of the lines: the picture is in the center, with black above it. */
    Gpu_Control(0x07000000 | 0x10 | (0x10 + 120) << 10);
    Window_NextFrame();
    Check("the center of the low picture", ColorAt(25, 50), 0xFF0000);
    Check("the place above the low picture", ColorAt(25, 10), 0);
}

/* The wide picture, with COLUMNS more columns at each side. The sides are green, and the center is red and blue. */
static void CheckWidePicture(int columns)
{
    SDL_Window **windows = SDL_GetWindows(NULL);
    int width = 0, height = 0, x, y;
    int all = 320 + 2 * columns;
    unsigned int scale = 4;
    SDL_Rect screen;
    int left = columns * 100 / all, right = (columns + 320) * 100 / all; /* the parts of 100 before an edge */

    SDL_GetWindowSize(windows[0], &width, &height);
    SDL_free(windows);
    /* The largest whole multiple that goes on the screen of the dummy driver. */
    Check("there is a screen", SDL_GetDisplayUsableBounds(SDL_GetPrimaryDisplay(), &screen), 1);
    while (scale > 1 && (all * (int)scale > screen.w || 240 * (int)scale > screen.h)) {
        scale--;
    }
    Check("the width of the wide window", (unsigned int)width, (unsigned int)all * scale);
    Check("the height of the wide window", (unsigned int)height, 240 * scale);
    Gpu_SetSides(columns);
    for (y = 0; y < 240; y++) {
        for (x = 0; x < 320; x++) {
            gGpuVram[y][x] = x < 160 ? 0x001F : 0x7C00;
        }
        for (x = 0; x < 2 * columns; x++) {
            gGpuSides[y][x] = 0x03E0;
        }
    }
    Gpu_Control(0x05000000);
    Gpu_Control(0x06000000 | 0x260 | (0x260 + 2560) << 12);
    Gpu_Control(0x07000000 | 0x10 | (0x10 + 240) << 10);
    Gpu_Control(0x08000001);
    Gpu_Control(0x03000000);
    Window_NextFrame();
    Check("the left edge", ColorAt(0, 50), 0x00FF00);
    Check("the end of the left side", ColorAt(left, 50), 0x00FF00);
    Check("the start of the center", ColorAt(left + 1, 50), 0xFF0000);
    Check("the end of the center", ColorAt(right, 50), 0x0000FF);
    Check("the start of the right side", ColorAt(right + 1, 50), 0x00FF00);
    Check("the right edge", ColorAt(99, 50), 0x00FF00);
    Gpu_SetSides(0);
    Window_NextFrame();
    Check("the left side in a scene that is not wide", ColorAt(5, 50), 0);
    Check("the center in a scene that is not wide", ColorAt(left + 1, 50), 0xFF0000);
}

/* The place of the picture in a window of 1000 x 700. A read of the pixels does not have the border. */
static void CheckPlace(int whole, int x, int y, int w, int h)
{
    SDL_Window **windows = SDL_GetWindows(NULL);
    SDL_FRect place = { 0, 0, 0, 0 };

    CheckPicture();
    /* As a host that does not keep the shape: a full screen, or a window that fills a half of the screen. */
    SDL_SetWindowAspectRatio(windows[0], 0, 0);
    Check("the window has another size", SDL_SetWindowSize(windows[0], 1000, 700) && SDL_SyncWindow(windows[0]), 1);
    Window_NextFrame();
    Check("SDL gives the place", SDL_GetRenderLogicalPresentationRect(SDL_GetRenderer(windows[0]), &place), 1);
    SDL_free(windows);
    printf("%s: %g x %g at %g, %g\n", whole ? "whole multiples" : "the full height", place.w, place.h, place.x, place.y);
    Check("the left edge of the picture", (unsigned int)place.x, (unsigned int)x);
    Check("the top of the picture", (unsigned int)place.y, (unsigned int)y);
    Check("the width of the picture", (unsigned int)place.w, (unsigned int)w);
    Check("the height of the picture", (unsigned int)place.h, (unsigned int)h);
}

static void SendEvent(Uint32 type)
{
    SDL_Event event;

    SDL_zero(event);
    event.type = type;
    SDL_PushEvent(&event);
}

/* The player drags the EDGES of a window until its inner part is PLACE. The screen has room for 1900 x 1000. */
static void CheckDrag(const char *name, const DragPicture *picture, int edges, SDL_Rect place, SDL_Rect must)
{
    Drag_Rule(picture, edges, 1900, 1000, &place);
    printf("%s: %d x %d at %d, %d\n", name, place.w, place.h, place.x, place.y);
    Check(name, SDL_RectsEqual(&place, &must), 1);
}

static void CheckDragRule(void)
{
    static const DragPicture whole = { 320, 240, 1 }, wholeWide = { 560, 240, 1 };
    static const DragPicture free = { 320, 240, 0 }, freeWide = { 426, 240, 0 };
    const int corner = DRAG_BOTTOM | DRAG_RIGHT;

#define AT(...) (SDL_Rect){ __VA_ARGS__ }
    CheckDrag("before the middle of two steps", &whole, DRAG_BOTTOM, AT(100, 100, 640, 599), AT(100, 100, 640, 480));
    CheckDrag("the middle of two steps", &whole, DRAG_BOTTOM, AT(100, 100, 640, 600), AT(100, 100, 960, 720));
    CheckDrag("a side uses the width", &whole, DRAG_RIGHT, AT(100, 100, 900, 480), AT(100, 100, 960, 720));
    CheckDrag("the right edge stays", &whole, DRAG_LEFT, AT(100, 100, 900, 480), AT(40, 100, 960, 720));
    CheckDrag("the other corner stays", &whole, DRAG_TOP | DRAG_LEFT, AT(100, 100, 700, 500), AT(160, 120, 640, 480));
    CheckDrag("the smallest step", &whole, corner, AT(100, 100, 50, 20), AT(100, 100, 320, 240));
    CheckDrag("the height of the screen", &whole, DRAG_BOTTOM, AT(100, 100, 1280, 1090), AT(100, 100, 1280, 960));
    CheckDrag("the width of the screen", &wholeWide, DRAG_BOTTOM, AT(100, 100, 1680, 960), AT(100, 100, 1680, 720));
    CheckDrag("the shape from the height", &free, DRAG_BOTTOM, AT(100, 100, 640, 600), AT(100, 100, 800, 600));
    CheckDrag("the shape from the width", &free, DRAG_LEFT, AT(100, 100, 1000, 480), AT(100, 100, 1000, 750));
    CheckDrag("the wide shape", &freeWide, corner, AT(100, 100, 900, 480), AT(100, 100, 852, 480));
    CheckDrag("the smallest size", &free, DRAG_RIGHT, AT(100, 100, 9, 480), AT(100, 100, 320, 240));
    CheckDrag("the shape on the screen", &freeWide, DRAG_RIGHT, AT(100, 100, 1890, 480), AT(100, 100, 1775, 1000));
#undef AT
}

#ifdef _WIN32
/* Windows asks the window for the inner size W x H, as it does while the player drags the lower right corner. */
static void CheckMessage(int w, int h, int mustWidth, int mustHeight)
{
    SDL_Window **windows = SDL_GetWindows(NULL);
    HWND window = SDL_GetPointerProperty(SDL_GetWindowProperties(windows[0]), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
    RECT area, inner;
    int frameWidth, frameHeight;

    SDL_free(windows);
    if (window == NULL) {
        printf("ERROR: this is not a window of Windows.\n");
        exit(1);
    }
    GetWindowRect(window, &area);
    GetClientRect(window, &inner);
    frameWidth = (area.right - area.left) - inner.right;
    frameHeight = (area.bottom - area.top) - inner.bottom;
    area.right = area.left + w + frameWidth;
    area.bottom = area.top + h + frameHeight;
    Check("the answer to the message", (unsigned int)SendMessageW(window, WM_SIZING, WMSZ_BOTTOMRIGHT, (LPARAM)&area), TRUE);
    SetWindowPos(window, NULL, area.left, area.top, area.right - area.left, area.bottom - area.top,
                 SWP_NOZORDER | SWP_NOACTIVATE);
    Window_NextFrame();
    GetClientRect(window, &inner);
    printf("a drag to %d x %d gives %ld x %ld.\n", w, h, inner.right, inner.bottom);
    Check("the width after the drag", (unsigned int)inner.right, (unsigned int)mustWidth);
    Check("the height after the drag", (unsigned int)inner.bottom, (unsigned int)mustHeight);
}

static void CheckDragMessage(int isWhole)
{
    CheckMessage(700, 500, isWhole ? 640 : 667, isWhole ? 480 : 500);
    CheckMessage(400, 300, isWhole ? 320 : 400, isWhole ? 240 : 300);
    SendEvent(SDL_EVENT_RENDER_DEVICE_LOST); /* SDL can make the window again for the new renderer */
    Window_NextFrame();
    Window_NextFrame();
    CheckMessage(700, 500, isWhole ? 640 : 667, isWhole ? 480 : 500);
}
#endif

/* The first pixel at the right of the edge between red and blue, in a window with a whole multiple. */
static void CheckFilter(int isSmooth)
{
    unsigned int color;

    CheckPicture();
    Gpu_Control(0x07000000 | 0x10 | (0x10 + 240) << 10);
    Window_NextFrame();
    color = ColorAt(50, 50);
    printf("The color at the edge is %06x.\n", color);
    Check("the edge has red and blue", (color >> 16) != 0 && (color & 0xFF) != 0, (unsigned int)isSmooth);
}

/* The mean of one color (SHIFT 16, 8 or 0) in a part of the window. The CRT filter has scan lines and noise. */
static unsigned int Mean(int x, int y, int shift)
{
    unsigned int sum = 0;
    int i, j;
    SDL_Window **windows = SDL_GetWindows(NULL);
    SDL_Surface *surface = SDL_RenderReadPixels(SDL_GetRenderer(windows[0]), NULL);

    SDL_free(windows);
    if (surface == NULL) {
        printf("ERROR: the test cannot read the window: %s.\n", SDL_GetError());
        exit(1);
    }
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 32; j++) {
            Uint8 c[4];

            SDL_ReadSurfacePixel(surface, (surface->w - 32) * x / 100 + j, (surface->h - 32) * y / 100 + i, &c[0], &c[1],
                                 &c[2], &c[3]);
            sum += c[2 - shift / 8];
        }
    }
    SDL_DestroySurface(surface);
    return sum / 1024;
}

/* How much red the blue side has, in the columns 3 to 7 after the edge. */
static int RedBesideEdge(void)
{
    int sum = 0, i, j;
    SDL_Window **windows = SDL_GetWindows(NULL);
    SDL_Surface *surface = SDL_RenderReadPixels(SDL_GetRenderer(windows[0]), NULL);

    SDL_free(windows);
    if (surface == NULL) {
        printf("ERROR: the test cannot read the window: %s.\n", SDL_GetError());
        exit(1);
    }
    for (i = 0; i < 64; i++) {
        for (j = 3; j < 8; j++) {
            Uint8 c[4];

            SDL_ReadSurfacePixel(surface, surface->w / 2 + j, surface->h / 2 + i, &c[0], &c[1], &c[2], &c[3]);
            sum += c[0] - c[1]; /* green was never there, so it is the black of the filter */
        }
    }
    SDL_DestroySurface(surface);
    return sum / (64 * 5);
}

static void Fill(int left, int right)
{
    int x, y;

    for (y = 0; y < 240; y++) {
        for (x = 0; x < 320; x++) {
            gGpuVram[y][x] = (unsigned short)(x < 160 ? left : right);
        }
    }
}

/* Red at the left and blue at the right, or exit code 77 with no CRT filter. */
static void StartCrt(void)
{
    SDL_Window **windows = SDL_GetWindows(NULL);
    const char *name = SDL_GetRendererName(SDL_GetRenderer(windows[0]));
    int i;

    SDL_free(windows);
    if (strcmp(name, SDL_GPU_RENDERER) != 0) {
        printf("This computer cannot use the CRT filter, so there is no test of it.\n");
        exit(77);
    }
    Fill(0x001F, 0x7C00);
    Gpu_Control(0x05000000);
    Gpu_Control(0x06000000 | 0x260 | (0x260 + 2560) << 12);
    Gpu_Control(0x07000000 | 0x10 | (0x10 + 240) << 10);
    Gpu_Control(0x08000001);
    Gpu_Control(0x03000000);
    for (i = 0; i < 4; i++) {
        Window_NextFrame();
    }
}

/* No dark corners, no trail and no color edges, but a blur to the side. */
static void CheckCrtOptions(void)
{
    unsigned int center, corner;
    int beside;

    StartCrt();
    center = Mean(25, 50, 16);
    corner = Mean(0, 0, 16);
    beside = RedBesideEdge();
    printf("red: %u in the center of the left side, %u in the corner, %d beside the edge\n", center, corner, beside);
    Check("the corner is not darker", corner + 10 >= center, 1);
    Check("the blur brings red to the blue side", beside > 20, 1);
    Fill(0, 0);
    Window_NextFrame();
    Check("there is no trail", Mean(25, 50, 16) <= Mean(25, 50, 8) + 2, 1);
}

static void CheckCrt(void)
{
    unsigned int center, corner, trail;
    int i;

    StartCrt();
    printf("red beside the edge: %d\n", RedBesideEdge());
    Check("no blur: the blue side has no red", RedBesideEdge() <= 5, 1);
    center = Mean(25, 50, 16);
    corner = Mean(0, 0, 16);
    printf("red: %u in the center of the left side, %u in the corner\n", center, corner);
    Check("the left side is red", center > 100 && center > 2 * Mean(25, 50, 0), 1);
    Check("the right side is blue", Mean(75, 50, 0) > 2 * Mean(75, 50, 16), 1);
    Check("the corner is darker", corner + 10 < center, 1);
    /* The light stays for a short time after the picture goes to black. */
    Fill(0, 0);
    Window_NextFrame();
    trail = Mean(25, 50, 16);
    for (i = 0; i < 30; i++) {
        Window_NextFrame();
    }
    printf("red after the picture: %u in the first frame, %u after 31 frames\n", trail, Mean(25, 50, 16));
    Check("the trail is there", trail > 10 && trail < center, 1);
    /* The filter makes black a little brighter. Green was never there, so it shows this black. */
    Check("the trail ends", Mean(25, 50, 16) <= Mean(25, 50, 8) + 2, 1);
    /* A picture with another size, and a new renderer. */
    Fill(0x001F, 0x7C00);
    Gpu_Control(0x08000000);
    Window_NextFrame();
    Window_NextFrame();
    Check("the left side of a picture with 256 columns is red", Mean(25, 50, 16) > 100, 1);
    Gpu_Control(0x08000001);
    SendEvent(SDL_EVENT_RENDER_DEVICE_LOST);
    Window_NextFrame();
    Window_NextFrame();
    Check("the left side with a new device is red", Mean(25, 50, 16) > 100, 1);
}

/* SDL sends these events when the graphics device is lost. The textures of the program have no
   use then. */
static void CheckDevice(void)
{
    SDL_Window **windows = SDL_GetWindows(NULL);

    Gpu_Control(0x07000000 | 0x10 | (0x10 + 240) << 10);
    Window_NextFrame();
    SendEvent(SDL_EVENT_RENDER_DEVICE_RESET);
    Window_NextFrame();
    Window_NextFrame();
    Check("the picture after a reset of the device", ColorAt(25, 50), 0xFF0000);
    SendEvent(SDL_EVENT_RENDER_DEVICE_LOST);
    Window_NextFrame();
    Window_NextFrame();
    Check("the left side with a new device", ColorAt(25, 50), 0xFF0000);
    Check("the right side with a new device", ColorAt(75, 50), 0x0000FF);
    /* With no renderer, no frame can be drawn. The game goes on, and then the device comes back. */
    SDL_DestroyRenderer(SDL_GetRenderer(windows[0]));
    Window_NextFrame();
    Window_NextFrame();
    SendEvent(SDL_EVENT_RENDER_DEVICE_LOST);
    Window_NextFrame();
    Window_NextFrame();
    Check("the picture after some frames with no device", ColorAt(25, 50), 0xFF0000);
    SDL_free(windows);
}

static void CheckKeys(void)
{
    Window_NextFrame();
    Check("port 1 with no key", Held(0, 0), 0);
    Check("port 2", Held(1, 0), 0xFFFFFFFF);
    SendKey(SDL_SCANCODE_Z, true);
    SendKey(SDL_SCANCODE_UP, true);
    Window_NextFrame();
    Check("port 1 with two keys", Held(0, 0), BUTTON_CROSS | BUTTON_UP);
    SendKey(SDL_SCANCODE_Z, false);
    Window_NextFrame();
    Check("port 1 with one key", Held(0, 0), BUTTON_UP);
    {
        SDL_Event event;

        SDL_zero(event);
        event.type = SDL_EVENT_WINDOW_FOCUS_LOST;
        SDL_PushEvent(&event);
    }
    Window_NextFrame();
    Check("port 1 after another window is in front", Held(0, 0), 0);
}

static void SendText(const char *text)
{
    SDL_Event event;

    SDL_zero(event);
    event.type = SDL_EVENT_TEXT_INPUT;
    event.text.text = text;
    SDL_PushEvent(&event);
}

static void CheckText(const char *name, const char *is, const char *must)
{
    if (strcmp(is, must) != 0) {
        printf("ERROR: %s is \"%s\", and it must be \"%s\".\n", name, is, must);
        sErrors++;
    }
}

/* Z is the cross button, and X is the circle button. */
static void CheckEntry(void)
{
    char text[8] = "Town";

    Check("the entry starts", (unsigned int)Window_StartEntry(text, sizeof text), 1);
    SendKey(SDL_SCANCODE_BACKSPACE, true);
    SendKey(SDL_SCANCODE_BACKSPACE, false);
    SendKey(SDL_SCANCODE_Z, true);
    SendText("z\xC3\xA9!");
    Window_NextFrame();
    CheckText("the text", text, "Towz!");
    Check("the buttons during the entry", Held(0, 0), 0);
    SendText("123456");
    Window_NextFrame();
    CheckText("the full text", text, "Towz!12");
    Check("the entry waits", Window_Entry(), WINDOW_ENTRY_WAITS);
    SendKey(SDL_SCANCODE_RETURN, true);
    SendText("x");
    Window_NextFrame();
    Check("the end with Enter", Window_Entry(), WINDOW_ENTRY_DONE);
    CheckText("the text after the end", text, "Towz!12");
    Window_StopEntry();
    /* Escape cancels the entry, and it does not end the program. */
    Window_EndWithEscape();
    Window_StartEntry(text, sizeof text);
    SendKey(SDL_SCANCODE_ESCAPE, true);
    Window_NextFrame();
    Check("the end with Escape", Window_Entry(), WINDOW_ENTRY_CANCELED);
    Window_StopEntry();
    SendKey(SDL_SCANCODE_X, true);
    Window_NextFrame();
    Check("a button after the entry", Held(0, 0), BUTTON_CIRCLE);
}

/* ---- The fine pictures on the graphics card ---- */

#define CARD_SCALE 3
static DisplayPicture sCardPicture;

static const DisplayPicture *CardPicture(void)
{
    return &sCardPicture;
}

/* Draw a new fine picture: the left half has the color LEFT, and the right half has the color RIGHT. */
static void DrawOnCard(unsigned int left, unsigned int right)
{
    const GpuFineDrawer *drawer = FineCard_Drawer();
    const unsigned int words[] = { 0xE3000000u, 0xE4000000u | 239u << 10 | 319u, 0x60000000u | left, 0, 240u << 16 | 160u,
                                   0x60000000u | right, 160u, 240u << 16 | 160u };
    GpuFineStart start = { 0, 0, GPU_FINE_BLACK, CARD_SCALE, 0, gGpuVram[0], gGpuSides[0], gGpuVram[0] };
    GpuSettings settings;

    SDL_zero(settings);
    drawer->release(sCardPicture.card);
    drawer->start(&start);
    drawer->draw(words, SDL_arraysize(words), &settings);
    sCardPicture.card = drawer->end();
    Check("the card has a picture", sCardPicture.card != NULL, 1);
    sCardPicture.width = GPU_PICTURE_WIDTH * CARD_SCALE;
    sCardPicture.height = GPU_PICTURE_HEIGHT * CARD_SCALE;
    sCardPicture.scale = CARD_SCALE;
    sCardPicture.number++;
}

static void CheckCardPicture(int filter)
{
    SDL_Window **windows = SDL_GetWindows(NULL);
    static DisplayPicture again;
    int i;

    if (strcmp(SDL_GetRendererName(SDL_GetRenderer(windows[0])), SDL_GPU_RENDERER) != 0) {
        /* Windows is like this. Set SDL_VIDEO_DRIVER to "windows" for a test with a window on the screen. */
        printf("The graphics card cannot show a picture with no screen, so there is no test of it.\n");
        exit(77);
    }
    SDL_free(windows);
    Fill(0x03E0, 0x03E0); /* the picture of the game is green */
    Gpu_Control(0x05000000);
    Gpu_Control(0x06000000 | 0x260 | (0x260 + 2560) << 12);
    Gpu_Control(0x07000000 | 0x10 | (0x10 + 240) << 10);
    Gpu_Control(0x08000001);
    Gpu_Control(0x03000000);
    Window_SetPictureFunction(CardPicture);
    for (i = 0; i < 8; i++) { /* the pictures go around in the memory of the card */
        DrawOnCard(i & 1 ? 0x0000FF : 0xFF0000, i & 1 ? 0xFF0000 : 0x0000FF);
        Window_NextFrame();
    }
    if (filter == FILTER_CRT) {
        for (i = 0; i < 40; i++) {
            Window_NextFrame();
        }
        printf("CRT: %u and %u red, %u and %u blue\n", Mean(25, 50, 16), Mean(75, 50, 16), Mean(25, 50, 0), Mean(75, 50, 0));
        Check("CRT: the left side is red", Mean(25, 50, 16) > 100 && Mean(25, 50, 16) > 2 * Mean(25, 50, 0), 1);
        Check("CRT: the right side is blue", Mean(75, 50, 0) > 2 * Mean(75, 50, 16), 1);
    } else {
        Check("the left side", ColorAt(25, 50), 0xFF0000);
        Check("the right side", ColorAt(75, 50), 0x0000FF);
        Check("the edge has red and blue", (ColorAt(50, 50) >> 16) != 0 && (ColorAt(50, 50) & 0xFF) != 0, filter == FILTER_SMOOTH);
    }
    /* The last picture again (Smooth_Picture): it has no pixels, and the renderer can make new pictures at that time. */
    again = sCardPicture;
    again.card = NULL;
    Window_SetPictureFunction(NULL);
    FineCard_Release(sCardPicture.card);
    sCardPicture = again;
    Window_SetPictureFunction(CardPicture);
    Window_NextFrame();
    Check("the last picture again", Mean(25, 50, 16) > 100, 1);
    /* An error of the card: the window has another renderer, and it shows the picture of the game. */
    FineCard_Fail("the test asked for it");
    for (i = 0; i < 40; i++) {
        Window_NextFrame();
    }
    Check("the picture after an error of the card is green", Mean(25, 50, 8) > 100 && Mean(25, 50, 8) > 2 * Mean(25, 50, 16), 1);
}

static void CheckControllers(void)
{
    SDL_Joystick *first = AddController();
    SDL_Joystick *second;

    Window_NextFrame();
    Check("port 2 with one controller", Held(1, 0), 0xFFFFFFFF);
    SDL_SetJoystickVirtualButton(first, SDL_GAMEPAD_BUTTON_EAST, true);
    SDL_SetJoystickVirtualAxis(first, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, SDL_JOYSTICK_AXIS_MAX);
    SendKey(SDL_SCANCODE_RETURN, true);
    Window_NextFrame();
    Check("port 1 with a controller and a key", Held(0, 1), BUTTON_CIRCLE | BUTTON_R2 | BUTTON_START);
    SendKey(SDL_SCANCODE_RETURN, false);
    Window_NextFrame();
    Check("the small motor", (unsigned int)sHigh, 0xFFFF);
    Check("the large motor", (unsigned int)sLow, 0);
    Held(0, 0);
    Window_NextFrame();
    Check("the small motor after its end", (unsigned int)sHigh, 0);

    second = AddController();
    SDL_SetJoystickVirtualButton(second, SDL_GAMEPAD_BUTTON_DPAD_LEFT, true);
    Window_NextFrame();
    Window_NextFrame();
    Check("port 1 with two controllers", Held(0, 0), BUTTON_CIRCLE | BUTTON_R2);
    Check("port 2 with two controllers", Held(1, 0), BUTTON_LEFT);
    RemoveController(second);
    Window_NextFrame();
    Check("port 2 after its controller goes away", Held(1, 0), 0xFFFFFFFF);
    RemoveController(first);
    Window_NextFrame();
    Check("port 1 after its controller goes away", Held(0, 0), 0);
}

/* The controls that the player changed: another key, no key, a trigger, and another button. */
static void SetControls(void)
{
    Settings settings;
    int i;

    Settings_SetDefaults(&settings);
    for (i = 0; i < SETTINGS_BUTTONS; i++) {
        switch (gSettingsButtons[i].button) {
        case BUTTON_CROSS: settings.keys[i] = SDL_SCANCODE_K; break;
        case BUTTON_UP: settings.keys[i] = SETTINGS_NONE; break;
        case BUTTON_SQUARE: settings.pads[i] = SETTINGS_PAD_LEFT_TRIGGER; break;
        case BUTTON_L2: settings.pads[i] = SETTINGS_NONE; break;
        case BUTTON_R3: settings.pads[i] = SETTINGS_NONE; break;
        default: break;
        }
    }
    settings.keys[SETTINGS_2X_SPEED] = SDL_SCANCODE_F2;
    settings.pads[SETTINGS_2X_SPEED] = SDL_GAMEPAD_BUTTON_RIGHT_STICK;
    Window_UseSettings(&settings);
}

static void CheckChangedControls(void)
{
    SDL_Joystick *pad = AddController();

    Window_NextFrame();
    SendKey(SDL_SCANCODE_Z, true);
    SendKey(SDL_SCANCODE_UP, true);
    Window_NextFrame();
    Check("the old keys", Held(0, 0), 0);
    SendKey(SDL_SCANCODE_K, true);
    Window_NextFrame();
    Check("the new key", Held(0, 0), BUTTON_CROSS);
    SDL_SetJoystickVirtualAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, SDL_JOYSTICK_AXIS_MAX);
    Window_NextFrame();
    Check("the new use of a trigger", Held(0, 0), BUTTON_CROSS | BUTTON_SQUARE);
    /* The 2x speed mode: one change for each press, and no button for the game. */
    Window_UseSpeedKey();
    SendKey(SDL_SCANCODE_F1, true);
    Window_NextFrame();
    Check("the old key of the 2x speed mode", (unsigned int)Clock_IsDouble(), 0);
    SendKey(SDL_SCANCODE_F2, true);
    Window_NextFrame();
    Check("the new key of the 2x speed mode", (unsigned int)Clock_IsDouble(), 1);
    SDL_SetJoystickVirtualButton(pad, SDL_GAMEPAD_BUTTON_RIGHT_STICK, true);
    Window_NextFrame();
    Check("the controller button of the 2x speed mode", (unsigned int)Clock_IsDouble(), 0);
    Window_NextFrame();
    Check("a button that the player holds", (unsigned int)Clock_IsDouble(), 0);
    Check("the buttons of the game with it", Held(0, 0), BUTTON_CROSS | BUTTON_SQUARE);
    SDL_SetJoystickVirtualButton(pad, SDL_GAMEPAD_BUTTON_RIGHT_STICK, false);
    Window_NextFrame();
    SDL_SetJoystickVirtualButton(pad, SDL_GAMEPAD_BUTTON_RIGHT_STICK, true);
    Window_NextFrame();
    Check("the controller button again", (unsigned int)Clock_IsDouble(), 1);
    RemoveController(pad);
}

/* 60 frames need about one second. A slow computer needs more, so the limit is wide. */
static void CheckTime(void)
{
    Uint64 start;
    unsigned int time;
    int i;

    Window_NextFrame();
    start = SDL_GetTicksNS();
    for (i = 0; i < 60; i++) {
        Window_NextFrame();
    }
    time = (unsigned int)((SDL_GetTicksNS() - start) / 1000000);
    printf("60 frames: %u milliseconds.\n", time);
    if (time < 980 || time > 1500) {
        printf("ERROR: this time must be about 1003.\n");
        sErrors++;
    }
}

static unsigned int TimeOf(int steps)
{
    Uint64 start;
    int i;

    Clock_Step();
    start = SDL_GetTicksNS();
    for (i = 0; i < steps; i++) {
        Clock_Step();
    }
    return (unsigned int)((SDL_GetTicksNS() - start) / 1000000);
}

static void PressSpeedKey(void)
{
    SendKey(SDL_SCANCODE_F1, true);
    SendKey(SDL_SCANCODE_F1, false);
    Clock_Step();
}

/* 60 steps need about one second, and half of it at double speed. */
static void CheckSpeed(void)
{
    unsigned int normal, fast, held;

    Clock_SetHostFrame(Window_NextFrame);
    PressSpeedKey();
    Check("the speed key before the game has it", (unsigned int)Clock_IsDouble(), 0);
    Window_UseSpeedKey();
    CheckPicture(); /* the note goes away before the next one */
    normal = TimeOf(60);
    PressSpeedKey();
    Check("the speed key", (unsigned int)Clock_IsDouble(), 1);
    fast = TimeOf(60);
    Clock_HoldSpeed(1);
    held = TimeOf(60);
    Clock_HoldSpeed(0);
    PressSpeedKey();
    Check("the speed key again", (unsigned int)Clock_IsDouble(), 0);
    printf("60 steps: %u milliseconds, %u at double speed, %u while a movie plays.\n", normal, fast, held);
    Check("the time at normal speed", normal >= 980 && normal < 1500, 1);
    Check("the time at double speed", fast >= 490 && fast < 750, 1);
    Check("the time while a movie plays", held >= 970 && held < 1500, 1);
}

static void UseFilter(int filter, int hasOptions)
{
    Settings settings;

    Settings_SetDefaults(&settings);
    settings.filter = filter;
    if (hasOptions) {
        settings.crt[CRT_DARK_CORNERS] = 0;
        settings.crt[CRT_TRAIL] = 0;
        settings.crt[CRT_COLOR_EDGES] = 0;
        settings.crt[CRT_BLUR_ACROSS] = 500;
    }
    Window_UseSettings(&settings);
}

static int TestCard(const char *name, const char *graphics)
{
    int filter = strcmp(name, "card-crt") == 0 ? FILTER_CRT : strcmp(name, "card-smooth") == 0 ? FILTER_SMOOTH : FILTER_SHARP;

    SDL_SetMainReady();
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    if (!FineCard_Start((Graphics)Settings_GraphicsFromName(graphics), true)) {
        printf("This computer cannot use %s for the pictures, so there is no test of it: %s.\n", graphics, SDL_GetError());
        return 77;
    }
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "software"); /* after an error of the card */
    UseFilter(filter, 0);
    Window_Open(0);
    CheckCardPicture(filter);
    printf("%d errors.\n", sErrors);
    return sErrors != 0;
}

int main(int argc, char **argv)
{
    int ratio = argc == 3 && strcmp(argv[1], "wide") == 0 ? Wide_FromName(argv[2]) : -1, isCrt;

    if (argc == 3 && strncmp(argv[1], "card", 4) == 0) {
        return TestCard(argv[1], argv[2]);
    }
    if (argc != 2 && ratio < 0 && strcmp(argv[1], "sync") != 0) {
        printf("Usage: window-test state | wide RATIO | whole | full | drag | smooth | card vulkan | crt | crt-options | no-crt | controls | speed | sync vsync | entry | stop | close\n");
        return 2;
    }
    if (strcmp(argv[1], "drag") == 0) {
        CheckDragRule();
        printf("%d errors.\n", sErrors);
        return sErrors != 0;
    }
#ifdef _WIN32
    if (strcmp(argv[1], "drag-steps") == 0 || strcmp(argv[1], "drag-shape") == 0) {
        static Settings settings;

        Settings_SetDefaults(&settings);
        settings.whole_multiples = strcmp(argv[1], "drag-steps") == 0;
        Window_UseSettings(&settings);
        SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "windows");
        SDL_SetHint(SDL_HINT_RENDER_DRIVER, "software");
        Window_Open(0);
        CheckDragMessage(settings.whole_multiples);
        printf("%d errors.\n", sErrors);
        return sErrors != 0;
    }
#endif
    isCrt = strcmp(argv[1], "crt") == 0 || strcmp(argv[1], "crt-options") == 0;
    SDL_SetMainReady();
    /* The driver "offscreen" has no screen too, but it can use the graphics device. */
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, isCrt ? "offscreen" : "dummy");
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "software");
    /* The controllers of the computer must not change the test. */
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT, "0x0000/0x0000");
    if (strcmp(argv[1], "controls") == 0) {
        SetControls();
    }
    if (ratio >= 0) {
        Window_UseSides(Wide_RatioColumns(ratio));
    }
    if (strcmp(argv[1], "whole") == 0) {
        static Settings settings;

        Settings_SetDefaults(&settings);
        settings.whole_multiples = 1;
        Window_UseSettings(&settings);
    }
    if (strcmp(argv[1], "smooth") == 0) {
        UseFilter(FILTER_SMOOTH, 0);
    }
    if (isCrt || strcmp(argv[1], "no-crt") == 0) {
        UseFilter(FILTER_CRT, strcmp(argv[1], "crt-options") == 0);
    }
    if (strcmp(argv[1], "sync") == 0) {
        if (argc != 3 || Settings_SyncFromName(argv[2]) < 0) {
            printf("Give vsync, mailbox or immediate.\n");
            return 2;
        }
        Window_UseSync((ScreenSync)Settings_SyncFromName(argv[2]));
    }
    Window_Open(1);
    if (isCrt) {
        if (strcmp(argv[1], "crt") == 0) {
            CheckCrt();
        } else {
            CheckCrtOptions();
        }
        printf("%d errors.\n", sErrors);
        return sErrors != 0;
    }
    if (strcmp(argv[1], "smooth") == 0 || strcmp(argv[1], "no-crt") == 0) {
        CheckFilter(strcmp(argv[1], "smooth") == 0);
        printf("%d errors.\n", sErrors);
        return sErrors != 0;
    }
    if (ratio >= 0) {
        CheckWidePicture(Wide_RatioColumns(ratio));
        printf("%d errors.\n", sErrors);
        return sErrors != 0;
    }
    if (strcmp(argv[1], "whole") == 0) {
        CheckPlace(1, 180, 110, 640, 480);
        printf("%d errors.\n", sErrors);
        return sErrors != 0;
    }
    if (strcmp(argv[1], "full") == 0) {
        CheckPlace(0, 33, 0, 933, 700);
        printf("%d errors.\n", sErrors);
        return sErrors != 0;
    }
    if (strcmp(argv[1], "state") == 0) {
        CheckPicture();
        CheckDevice();
        CheckKeys();
        CheckControllers();
        CheckTime();
        printf("%d errors.\n", sErrors);
        return sErrors != 0;
    }
    if (strcmp(argv[1], "controls") == 0) {
        CheckChangedControls();
        printf("%d errors.\n", sErrors);
        return sErrors != 0;
    }
    if (strcmp(argv[1], "speed") == 0 || strcmp(argv[1], "sync") == 0) {
        CheckSpeed();
        printf("%d errors.\n", sErrors);
        return sErrors != 0;
    }
    if (strcmp(argv[1], "entry") == 0) {
        CheckEntry();
        return sErrors != 0;
    }
    if (strcmp(argv[1], "stop") == 0) {
        Platform_StopAtFunction("Test");
    }
    if (strcmp(argv[1], "close") == 0) {
        SDL_Event event;

        SDL_zero(event);
        event.type = SDL_EVENT_QUIT;
        SDL_PushEvent(&event);
        Window_NextFrame();
        printf("ERROR: the program did not end.\n");
        return 1;
    }
    return 2;
}
