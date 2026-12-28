/* The size of the window while the player drags it (window_drag.h). */
#include <stdio.h>

#include "window_drag.h"

#ifdef _WIN32
#include <windows.h>
#endif

static int Limit(int value, int least, int most)
{
    return value > most && most >= least ? most : value < least ? least : value;
}

void Drag_Rule(const DragPicture *picture, int edges, int mostWidth, int mostHeight, SDL_Rect *place)
{
    const int width = picture->width, height = picture->height;
    /* A side gives the width. The top, the bottom and the corners give the height. */
    const int isSide = !(edges & (DRAG_TOP | DRAG_BOTTOM));
    int w, h;

    if (picture->is_whole) {
        const int most = SDL_min(mostWidth / width, mostHeight / height);
        /* the nearest one */
        int scale = isSide ? (place->w + width / 2) / width : (place->h + height / 2) / height;

        scale = Limit(scale, 1, most);
        w = width * scale;
        h = height * scale;
    } else {
        /* The most height for the two limits. The picture at 1x is the smallest one. */
        const int most = SDL_min(mostHeight, mostWidth * height / width);

        h = Limit(isSide ? place->w * height / width : place->h, height, most);
        w = isSide && h == place->w * height / width ? place->w : (h * width + height / 2) / height;
    }
    if (edges & DRAG_LEFT) {
        place->x += place->w - w;
    }
    if (edges & DRAG_TOP) {
        place->y += place->h - h;
    }
    place->w = w;
    place->h = h;
}

#ifdef _WIN32

static DragPicture sPicture;
static WNDPROC sNext; /* the window procedure of SDL */

static int Edges(WPARAM edge)
{
    static const int edges[] = {
        [WMSZ_LEFT] = DRAG_LEFT,
        [WMSZ_RIGHT] = DRAG_RIGHT,
        [WMSZ_TOP] = DRAG_TOP,
        [WMSZ_TOPLEFT] = DRAG_TOP | DRAG_LEFT,
        [WMSZ_TOPRIGHT] = DRAG_TOP | DRAG_RIGHT,
        [WMSZ_BOTTOM] = DRAG_BOTTOM,
        [WMSZ_BOTTOMLEFT] = DRAG_BOTTOM | DRAG_LEFT,
        [WMSZ_BOTTOMRIGHT] = DRAG_BOTTOM | DRAG_RIGHT,
    };

    return edge < SDL_arraysize(edges) ? edges[edge] : 0;
}

/* AREA is the window with its frame. The result is 0 if Windows does not give the sizes. */
static int ChangeDrag(HWND window, int edges, RECT *area)
{
    RECT outer, inner;
    MONITORINFO screen = { .cbSize = sizeof(screen) };
    SDL_Rect place;
    int frameWidth, frameHeight;

    if (edges == 0 || !GetWindowRect(window, &outer) || !GetClientRect(window, &inner) ||
        !GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &screen)) {
        return 0;
    }
    /* The frame has the same size at each size of the window, so the place of the inner part in it has no effect. */
    frameWidth = (outer.right - outer.left) - inner.right;
    frameHeight = (outer.bottom - outer.top) - inner.bottom;
    place.x = area->left;
    place.y = area->top;
    place.w = area->right - area->left - frameWidth;
    place.h = area->bottom - area->top - frameHeight;
    Drag_Rule(&sPicture, edges, screen.rcWork.right - screen.rcWork.left - frameWidth,
              screen.rcWork.bottom - screen.rcWork.top - frameHeight, &place);
    area->left = place.x;
    area->top = place.y;
    area->right = place.x + place.w + frameWidth;
    area->bottom = place.y + place.h + frameHeight;
    return 1;
}

/* Windows sends this message directly to the window, so SDL_SetWindowsMessageHook does not get it. */
static LRESULT CALLBACK DragProcedure(HWND window, UINT message, WPARAM first, LPARAM second)
{
    if (message == WM_SIZING && ChangeDrag(window, Edges(first), (RECT *)second)) {
        return TRUE;
    }
    return CallWindowProcW(sNext, window, message, first, second);
}

void Drag_Use(SDL_Window *window, const DragPicture *picture)
{
    HWND handle = SDL_GetPointerProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
    WNDPROC now;

    sPicture = *picture;
    if (handle == NULL) {
        return; /* a video driver with no screen */
    }
    now = (WNDPROC)GetWindowLongPtrW(handle, GWLP_WNDPROC);
    if (now != DragProcedure) {
        sNext = now;
        SetWindowLongPtrW(handle, GWLP_WNDPROC, (LONG_PTR)DragProcedure);
    }
}

#else

void Drag_Use(SDL_Window *window, const DragPicture *picture)
{
    const float shape = (float)picture->width / (float)picture->height;

    if (!SDL_SetWindowAspectRatio(window, shape, shape)) {
        fprintf(stderr, "The window cannot keep the shape of the picture: %s.\n", SDL_GetError());
    }
}

#endif
